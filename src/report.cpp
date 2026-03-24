#include "report.h"
#include <iostream>

void printReport(const GeoTiffInfo& info, const SrsVerifyResult& result,
                 std::optional<int> expectedEpsg) {
    std::cout << "File: " << info.filePath << "\n";
    std::cout << "Dimensions: " << info.rasterXSize << " x " << info.rasterYSize
              << ", " << info.bandCount << " band(s)\n\n";

    std::cout << "SRS Verification Report:\n";
    std::cout << "  WKT Syntax:       " << (result.syntaxValid ? "VALID" : "INVALID") << "\n";
    std::cout << "  WKT Structure:    " << (result.structureValid ? "VALID" : "INVALID") << "\n";

    if (!result.projectionName.empty()) {
        std::cout << "  Projection Name:  " << result.projectionName << "\n";
    }

    if (result.epsgIdentified) {
        std::cout << "  Authority:        " << result.authorityName
                  << ":" << result.authorityCode << "\n";
        std::cout << "  EPSG Identified:  YES (" << result.identifiedEpsgCode << ")\n";
    } else {
        std::cout << "  EPSG Identified:  NO\n";
    }

    if (expectedEpsg.has_value()) {
        std::cout << "  Expected EPSG:    " << expectedEpsg.value() << "\n";
        std::cout << "  EPSG Match:       "
                  << (result.epsgMatchesExpected ? "PASS" : "FAIL") << "\n";
    }

    if (!result.errorMessage.empty()) {
        std::cout << "  Error:            " << result.errorMessage << "\n";
    }

    if (!result.prettyWkt.empty()) {
        std::cout << "\nWKT:\n" << result.prettyWkt << "\n";
    }
}
