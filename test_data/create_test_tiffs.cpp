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

    // Broken Equirectangular WKT (the problematic WKT from drone/imagery software)
    const char* brokenEquirectangularWkt =
        "PROJCS[\"unnamed\","
        "GEOGCS[\"WGS 84\","
        "DATUM[\"WGS_1984\","
        "SPHEROID[\"WGS 84\",6378137,298.257223563,"
        "AUTHORITY[\"EPSG\",\"7030\"]],"
        "AUTHORITY[\"EPSG\",\"6326\"]],"
        "PRIMEM[\"Greenwich\",0,"
        "AUTHORITY[\"EPSG\",\"8901\"]],"
        "UNIT[\"degree\",0.0174532925199433,"
        "AUTHORITY[\"EPSG\",\"9122\"]],"
        "AUTHORITY[\"EPSG\",\"4326\"]],"
        "PROJECTION[\"Equirectangular\"],"
        "PARAMETER[\"latitude_of_origin\",33.0553853591066],"
        "PARAMETER[\"central_meridian\",-117.035967623081],"
        "PARAMETER[\"false_easting\",0],"
        "PARAMETER[\"false_northing\",0],"
        "UNIT[\"metre\",1,"
        "AUTHORITY[\"EPSG\",\"9001\"]],"
        "AXIS[\"Easting\",EAST],"
        "AXIS[\"Northing\",NORTH]]";
    createTestTiff("test_data/broken_equirectangular.tif", brokenEquirectangularWkt);

    return 0;
}
