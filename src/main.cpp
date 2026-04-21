#include <iostream>
#include <optional>
#include <string>
#include <cstring>
#include <gdal_priv.h>

#include "geotiff_reader.h"
#include "srs_verifier.h"
#include "wkt_fixer.h"
#include "report.h"
#include "srsverify_errors.h"
#include "gdal_version_info.h"

static void printUsage(const char* progName) {
    std::cerr << "Usage: " << progName
              << " <geotiff_path> [--expected-epsg <code>] [--fix [--output <path>]]\n";
}

int main(int argc, char* argv[]) {
    if (argc >= 2 && std::strcmp(argv[1], "--gdal-version") == 0) {
        GdalVersionInfo ver = getGdalVersionInfo();
        std::cout << "GDAL compile-time version: " << ver.compileVersion << "\n"
                  << "GDAL runtime version:      " << ver.runtimeVersion << "\n";
        if (!ver.versionsMatch) {
            std::cout << "WARNING: compile-time and runtime versions differ!\n";
        }
        return 0;
    }

    if (argc < 2) {
        printUsage(argv[0]);
        return 2;
    }

    std::string filePath = argv[1];
    std::optional<int> expectedEpsg;
    bool fixMode = false;
    std::optional<std::string> outputPath;

    for (int i = 2; i < argc; ++i) {
        if (std::strcmp(argv[i], "--expected-epsg") == 0 && i + 1 < argc) {
            expectedEpsg = std::stoi(argv[++i]);
        } else if (std::strcmp(argv[i], "--fix") == 0) {
            fixMode = true;
        } else if (std::strcmp(argv[i], "--output") == 0 && i + 1 < argc) {
            outputPath = argv[++i];
        } else {
            std::cerr << "Unknown option: " << argv[i] << "\n";
            printUsage(argv[0]);
            return 2;
        }
    }

    GDALAllRegister();

    auto [info, err] = readGeoTiff(filePath);
    if (err != SrsVerifyError::Success) {
        std::cerr << "Error: " << errorToString(err) << ": " << filePath << "\n";
        return 2;
    }

    std::string wktToVerify = info.wkt;

    if (fixMode) {
        WktFixResult fixResult = fixWkt(info.wkt);
        printFixReport(fixResult);

        if (fixResult.fixSucceeded) {
            wktToVerify = fixResult.correctedWkt;

            if (outputPath.has_value()) {
                bool written = writeFixedWkt(info.filePath, fixResult.correctedWkt,
                                             outputPath.value());
                if (written) {
                    std::cout << "Fixed WKT written to: " << outputPath.value() << "\n\n";
                } else {
                    std::cerr << "Error: Failed to write fixed WKT to: "
                              << outputPath.value() << "\n";
                }
            } else {
                std::cout << "(Dry run: use --output <path> to write the fix)\n\n";
            }
        } else {
            std::cerr << "Warning: Fix did not succeed; verifying original WKT.\n\n";
        }
    }

    SrsVerifyResult result = verifySrs(wktToVerify, expectedEpsg);
    printReport(info, result, expectedEpsg);

    // Determine exit code
    if (!result.syntaxValid || !result.structureValid) {
        return 1;
    }
    if (expectedEpsg.has_value() && !result.epsgMatchesExpected) {
        return 1;
    }

    return 0;
}
