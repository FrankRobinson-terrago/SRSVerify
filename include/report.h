#pragma once

#include "geotiff_reader.h"
#include "srs_verifier.h"
#include <optional>

void printReport(const GeoTiffInfo& info, const SrsVerifyResult& result,
                 std::optional<int> expectedEpsg = std::nullopt);
