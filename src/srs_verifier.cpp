#include "srs_verifier.h"
#include <ogr_spatialref.h>

SrsVerifyResult verifySrs(const std::string& wkt, std::optional<int> expectedEpsg) {
    SrsVerifyResult result;

    OGRSpatialReference srs;

    // Step 1: Parse WKT
    char* wktPtr = const_cast<char*>(wkt.c_str());
    OGRErr err = srs.importFromWkt(&wktPtr);
    if (err != OGRERR_NONE) {
        result.syntaxValid = false;
        result.errorMessage = "importFromWkt failed with error code " + std::to_string(err);
        return result;
    }
    result.syntaxValid = true;

    // Step 2: Validate structure
    err = srs.Validate();
    result.structureValid = (err == OGRERR_NONE);

    // Step 3: Identify EPSG
    srs.AutoIdentifyEPSG();

    // Try PROJCS first (projected CRS), then GEOGCS (geographic CRS)
    const char* authName = srs.GetAuthorityName("PROJCS");
    const char* authCode = srs.GetAuthorityCode("PROJCS");

    if (!authName || !authCode) {
        authName = srs.GetAuthorityName("GEOGCS");
        authCode = srs.GetAuthorityCode("GEOGCS");
    }

    if (authName && authCode) {
        result.authorityName = authName;
        result.authorityCode = authCode;
        result.epsgIdentified = true;
        result.identifiedEpsgCode = std::stoi(authCode);
    }

    // Get projection name
    const char* projName = srs.GetAttrValue("PROJCS");
    if (!projName) {
        projName = srs.GetAttrValue("GEOGCS");
    }
    if (projName) {
        result.projectionName = projName;
    }

    // Pretty-print WKT
    char* prettyWkt = nullptr;
    srs.exportToPrettyWkt(&prettyWkt);
    if (prettyWkt) {
        result.prettyWkt = prettyWkt;
        CPLFree(prettyWkt);
    }

    // Step 4: Match against expected EPSG (if provided)
    if (expectedEpsg.has_value()) {
        OGRSpatialReference expectedSrs;
        OGRErr epsgErr = expectedSrs.importFromEPSG(expectedEpsg.value());
        if (epsgErr == OGRERR_NONE) {
            result.epsgMatchesExpected = srs.IsSame(&expectedSrs) != 0;
        } else {
            result.errorMessage = "Invalid expected EPSG code: " +
                                  std::to_string(expectedEpsg.value());
        }
    }

    return result;
}
