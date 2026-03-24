#pragma once

#include <string>
#include <vector>

enum class WktIssueType {
    UnnamedProjection,         // PROJCS["unnamed"]
    NonStandardProjectionName, // Unrecognized projection alias
    WrongParameterName,        // e.g., latitude_of_origin -> standard_parallel_1
    MissingAuthority,          // No AUTHORITY on PROJCS node
    ValidateFailure,           // Validate() still fails after fixes
};

struct WktIssue {
    WktIssueType type;
    std::string description;
    std::string originalValue;
    std::string correctedValue;
};

struct WktFixResult {
    std::string originalWkt;
    std::string correctedWkt;
    std::vector<WktIssue> issuesFound;
    bool fixSucceeded = false;   // true if corrected WKT passes Validate()
    std::string errorMessage;
};

// Diagnose and fix WKT issues. Returns the result with all issues and the corrected WKT.
WktFixResult fixWkt(const std::string& wkt);

// Write corrected WKT back into a GeoTIFF file.
// If outputPath is empty, overwrites the input file in-place.
bool writeFixedWkt(const std::string& inputPath,
                   const std::string& correctedWkt,
                   const std::string& outputPath = "");
