#pragma once

#include "hexdrift/model.hpp"

namespace hexdrift {

[[nodiscard]] DriftReport analyze(const Dataset& baseline, const Dataset& current, const ScanOptions& options);

} // namespace hexdrift
