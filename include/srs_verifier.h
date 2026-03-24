#pragma once

#include <string>
#include <optional>

struct SrsVerifyResult {
    bool syntaxValid = false;
    bool structureValid = false;
    bool epsgIdentified = false;
    int identifiedEpsgCode = 0;
    bool epsgMatchesExpected = false;
    std::string prettyWkt;
    std::string authorityName;
    std::string authorityCode;
    std::string projectionName;
    std::string errorMessage;
};

SrsVerifyResult verifySrs(const std::string& wkt, std::optional<int> expectedEpsg = std::nullopt);
