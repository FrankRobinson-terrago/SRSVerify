#pragma once

#include "geotiff_reader.h"
#include "srs_verifier.h"
#include "wkt_fixer.h"
#include <optional>

void printReport(const GeoTiffInfo& info, const SrsVerifyResult& result,
                 std::optional<int> expectedEpsg = std::nullopt);

void printFixReport(const WktFixResult& fixResult);
