#include <gdal_priv.h>
#include <ogr_spatialref.h>
#include <iostream>

void createTestTiff(const char* filename, const char* srsWkt) {
    GDALDriver* driver = GetGDALDriverManager()->GetDriverByName("GTiff");
    GDALDataset* ds = driver->Create(filename, 16, 16, 1, GDT_Byte, nullptr);
    if (srsWkt) {
        ds->SetProjection(srsWkt);
    }
    GDALClose(ds);
    std::cout << "Created: " << filename << "\n";
}

int main() {
    GDALAllRegister();

    // WGS84 (EPSG:4326)
    OGRSpatialReference srs4326;
    srs4326.importFromEPSG(4326);
    char* wkt4326 = nullptr;
    srs4326.exportToWkt(&wkt4326);
    createTestTiff("test_data/valid_epsg4326.tif", wkt4326);
    CPLFree(wkt4326);

    // UTM Zone 17N (EPSG:32617)
    OGRSpatialReference srs32617;
    srs32617.importFromEPSG(32617);
    char* wkt32617 = nullptr;
    srs32617.exportToWkt(&wkt32617);
    createTestTiff("test_data/valid_epsg32617.tif", wkt32617);
    CPLFree(wkt32617);

    // Plain TIFF, no SRS
    createTestTiff("test_data/no_srs.tif", nullptr);

    return 0;
}
