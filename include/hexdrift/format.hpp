#pragma once

#include <string>

#include "hexdrift/model.hpp"

namespace hexdrift {

[[nodiscard]] std::string format_text(const DriftReport& report, const ScanOptions& options);
[[nodiscard]] std::string format_json(const DriftReport& report);

} // namespace hexdrift
