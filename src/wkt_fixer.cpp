#include "wkt_fixer.h"
#include <ogr_spatialref.h>
#include <gdal_priv.h>
#include <cpl_conv.h>
#include <filesystem>
#include <sstream>

WktFixResult fixWkt(const std::string& wkt) {
    WktFixResult result;
    result.originalWkt = wkt;

    OGRSpatialReference srs;

    // Step A: Parse the WKT
    char* wktPtr = const_cast<char*>(wkt.c_str());
    OGRErr err = srs.importFromWkt(&wktPtr);
    if (err != OGRERR_NONE) {
        result.errorMessage = "Cannot parse WKT (syntax error, code " +
                              std::to_string(err) + "). Fixer cannot help.";
        return result;
    }

    // Step B: Fix Equirectangular parameter names (the core fix)
    const char* projName = srs.GetAttrValue("PROJECTION");
    if (projName && std::string(projName) == "Equirectangular") {
        // Read current parameter values
        double latOfOrigin = srs.GetProjParm(SRS_PP_LATITUDE_OF_ORIGIN, 0.0);
        double centralMeridian = srs.GetProjParm(SRS_PP_CENTRAL_MERIDIAN, 0.0);
        double falseEasting = srs.GetProjParm(SRS_PP_FALSE_EASTING, 0.0);
        double falseNorthing = srs.GetProjParm(SRS_PP_FALSE_NORTHING, 0.0);

        // If latitude_of_origin is non-zero, it's being misused as standard_parallel_1
        if (latOfOrigin != 0.0) {
            WktIssue issue;
            issue.type = WktIssueType::WrongParameterName;
            issue.description = "latitude_of_origin (" +
                                std::to_string(latOfOrigin) +
                                ") should be standard_parallel_1 for Equirectangular; "
                                "latitude_of_origin reset to 0";
            issue.originalValue = "latitude_of_origin=" + std::to_string(latOfOrigin);
            issue.correctedValue = "standard_parallel_1=" + std::to_string(latOfOrigin) +
                                   ", latitude_of_origin=0";
            result.issuesFound.push_back(issue);

            // Re-set the projection with correct parameter semantics
            // SetEquirectangular2: (centerLat, centerLon, pseudoStdParallel1, FE, FN)
            srs.SetEquirectangular2(
                0.0,              // latitude_of_origin = 0 (center latitude)
                centralMeridian,  // central_meridian stays the same
                latOfOrigin,      // standard_parallel_1 = the old latitude_of_origin
                falseEasting,
                falseNorthing
            );
        }
    }

    // Step C: Fix the PROJCS name
    const char* projcsName = srs.GetAttrValue("PROJCS");
    if (projcsName && (std::string(projcsName) == "unnamed" ||
                       std::string(projcsName).empty())) {
        const char* geogcsName = srs.GetAttrValue("GEOGCS");
        const char* projMethod = srs.GetAttrValue("PROJECTION");
        std::string newName = std::string(projMethod ? projMethod : "Custom") +
                              " / " + (geogcsName ? geogcsName : "Unknown") +
                              " / Custom";

        WktIssue issue;
        issue.type = WktIssueType::UnnamedProjection;
        issue.description = "PROJCS name was \"unnamed\"; set to descriptive name";
        issue.originalValue = projcsName;
        issue.correctedValue = newName;
        result.issuesFound.push_back(issue);

        srs.SetProjCS(newName.c_str());
    }

    // Step D: Attempt EPSG identification
    srs.AutoIdentifyEPSG();

    // Check if PROJCS authority is still missing (expected for custom CRS)
    const char* authName = srs.GetAuthorityName("PROJCS");
    if (!authName) {
        WktIssue issue;
        issue.type = WktIssueType::MissingAuthority;
        issue.description = "No EPSG authority on PROJCS (expected for custom CRS)";
        issue.originalValue = "(none)";
        issue.correctedValue = "(none - custom CRS)";
        result.issuesFound.push_back(issue);
    }

    // Step E: Validate the corrected WKT
    OGRErr valErr = srs.Validate();
    result.fixSucceeded = (valErr == OGRERR_NONE);

    if (!result.fixSucceeded) {
        WktIssue issue;
        issue.type = WktIssueType::ValidateFailure;
        issue.description = "Validate() still fails after fixes (error code " +
                            std::to_string(valErr) + ")";
        result.issuesFound.push_back(issue);
    }

    // Step F: Export corrected WKT
    char* correctedWkt = nullptr;
    srs.exportToWkt(&correctedWkt);
    if (correctedWkt) {
        result.correctedWkt = correctedWkt;
        CPLFree(correctedWkt);
    }

    return result;
}

bool writeFixedWkt(const std::string& inputPath,
                   const std::string& correctedWkt,
                   const std::string& outputPath) {
    std::string targetPath = outputPath.empty() ? inputPath : outputPath;

    // If output differs from input, copy the file first
    if (!outputPath.empty() && outputPath != inputPath) {
        std::error_code ec;
        std::filesystem::copy_file(inputPath, outputPath,
                                   std::filesystem::copy_options::overwrite_existing, ec);
        if (ec) {
            return false;
        }
    }

    // Open the target file for update and set the new projection
    GDALDataset* dataset = static_cast<GDALDataset*>(
        GDALOpen(targetPath.c_str(), GA_Update));
    if (!dataset) {
        return false;
    }

    CPLErr err = dataset->SetProjection(correctedWkt.c_str());
    GDALClose(dataset);

    return (err == CE_None);
}
