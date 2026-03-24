#pragma once

#include <string>
#include <utility>
#include "srsverify_errors.h"

struct GeoTiffInfo {
    std::string filePath;
    std::string wkt;
    int rasterXSize = 0;
    int rasterYSize = 0;
    int bandCount = 0;
};

std::pair<GeoTiffInfo, SrsVerifyError> readGeoTiff(const std::string& filePath);
