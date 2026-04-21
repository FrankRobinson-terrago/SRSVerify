#pragma once

#include <string>

struct GdalVersionInfo {
    // Compile-time (from gdal_version.h macros)
    int compileMajor;
    int compileMinor;
    int compileRev;
    std::string compileVersion;

    // Runtime (from GDALVersionInfo())
    int runtimeMajor;
    int runtimeMinor;
    int runtimeRev;
    std::string runtimeVersion;

    bool versionsMatch;
};

GdalVersionInfo getGdalVersionInfo();
