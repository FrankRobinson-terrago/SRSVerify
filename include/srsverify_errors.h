#pragma once

#include <string>

enum class SrsVerifyError {
    Success = 0,
    FileNotFound,
    NotATiff,
    NotAGeoTiff,
    WktExtractionFailed,
    WktSyntaxInvalid,
    WktValidationFailed,
    EpsgMismatch,
    EpsgNotIdentifiable,
    UnexpectedError
};

inline std::string errorToString(SrsVerifyError err) {
    switch (err) {
        case SrsVerifyError::Success:             return "Success";
        case SrsVerifyError::FileNotFound:        return "File not found";
        case SrsVerifyError::NotATiff:            return "Not a valid TIFF file";
        case SrsVerifyError::NotAGeoTiff:         return "TIFF has no SRS/GeoTIFF information";
        case SrsVerifyError::WktExtractionFailed: return "Failed to extract WKT";
        case SrsVerifyError::WktSyntaxInvalid:    return "WKT syntax is invalid";
        case SrsVerifyError::WktValidationFailed: return "WKT validation failed";
        case SrsVerifyError::EpsgMismatch:        return "EPSG code does not match expected";
        case SrsVerifyError::EpsgNotIdentifiable: return "Could not identify EPSG code";
        case SrsVerifyError::UnexpectedError:     return "Unexpected error";
        default:                                  return "Unknown error";
    }
}
