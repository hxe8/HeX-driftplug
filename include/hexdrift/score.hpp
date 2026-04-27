#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "hexdrift/model.hpp"

namespace hexdrift {

struct ScoreBreakdown {
    std::uint32_t value{0};
    std::vector<std::string> reasons;
};

[[nodiscard]] ScoreBreakdown score_grant(const Grant& grant);

} // namespace hexdrift
