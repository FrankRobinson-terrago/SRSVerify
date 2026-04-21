#include <cstdlib>
#include <string>
#include <gdal_version.h>
#include <gdal.h>

#include "gdal_version_info.h"

GdalVersionInfo getGdalVersionInfo() {
    GdalVersionInfo info;

    // Compile-time version from macros
    info.compileMajor = GDAL_VERSION_MAJOR;
    info.compileMinor = GDAL_VERSION_MINOR;
    info.compileRev = GDAL_VERSION_REV;
    info.compileVersion = std::to_string(info.compileMajor) + "."
                        + std::to_string(info.compileMinor) + "."
                        + std::to_string(info.compileRev);

    // Runtime version from GDALVersionInfo()
    // VERSION_NUM returns a string like "3090100" (MAJOR*1000000 + MINOR*10000 + REV*100)
    int versionNum = std::atoi(GDALVersionInfo("VERSION_NUM"));
    info.runtimeMajor = versionNum / 1000000;
    info.runtimeMinor = (versionNum / 10000) % 100;
    info.runtimeRev = (versionNum / 100) % 100;

    info.runtimeVersion = GDALVersionInfo("RELEASE_NAME");

    info.versionsMatch = (info.compileMajor == info.runtimeMajor)
                      && (info.compileMinor == info.runtimeMinor)
                      && (info.compileRev == info.runtimeRev);

    return info;
}
