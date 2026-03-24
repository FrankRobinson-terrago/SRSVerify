#include <iostream>
#include <optional>
#include <string>
#include <cstring>
#include <gdal_priv.h>

#include "geotiff_reader.h"
#include "srs_verifier.h"
#include "report.h"
#include "srsverify_errors.h"

static void printUsage(const char* progName) {
    std::cerr << "Usage: " << progName << " <geotiff_path> [--expected-epsg <code>]\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 2;
    }

    std::string filePath = argv[1];
    std::optional<int> expectedEpsg;

    for (int i = 2; i < argc; ++i) {
        if (std::strcmp(argv[i], "--expected-epsg") == 0 && i + 1 < argc) {
            expectedEpsg = std::stoi(argv[++i]);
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

    SrsVerifyResult result = verifySrs(info.wkt, expectedEpsg);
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
