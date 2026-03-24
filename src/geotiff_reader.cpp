#include "geotiff_reader.h"
#include <filesystem>
#include <gdal_priv.h>

std::pair<GeoTiffInfo, SrsVerifyError> readGeoTiff(const std::string& filePath) {
    GeoTiffInfo info;
    info.filePath = filePath;

    if (!std::filesystem::exists(filePath)) {
        return {info, SrsVerifyError::FileNotFound};
    }

    GDALDataset* dataset = static_cast<GDALDataset*>(
        GDALOpen(filePath.c_str(), GA_ReadOnly));

    if (!dataset) {
        return {info, SrsVerifyError::NotATiff};
    }

    const char* wkt = dataset->GetProjectionRef();
    if (!wkt || std::string(wkt).empty()) {
        GDALClose(dataset);
        return {info, SrsVerifyError::NotAGeoTiff};
    }

    info.wkt = wkt;
    info.rasterXSize = dataset->GetRasterXSize();
    info.rasterYSize = dataset->GetRasterYSize();
    info.bandCount = dataset->GetRasterCount();

    GDALClose(dataset);
    return {info, SrsVerifyError::Success};
}
