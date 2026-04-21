cmake_minimum_required(VERSION 3.20)
project(SRSVerify LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GDAL CONFIG REQUIRED)

add_executable(srsverify
    src/main.cpp
    src/geotiff_reader.cpp
    src/srs_verifier.cpp
    src/wkt_fixer.cpp
    src/report.cpp
    src/gdal_version_info.cpp
)

target_include_directories(srsverify PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(srsverify PRIVATE GDAL::GDAL)

add_executable(create_test_tiffs test_data/create_test_tiffs.cpp)
target_link_libraries(create_test_tiffs PRIVATE GDAL::GDAL)
