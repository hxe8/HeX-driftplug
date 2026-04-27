#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace hexdrift {

struct Grant {
    std::string user;
    std::string tenant;
    std::string resource;
    std::string role;
    std::string source;
    std::string granted_at;

    [[nodiscard]] std::string key() const;
};

struct Dataset {
    std::vector<Grant> grants;
};

struct DriftFinding {
    Grant grant;
    std::uint32_t score{0};
    std::vector<std::string> reasons;
};

struct DriftReport {
    std::size_t baseline_count{0};
    std::size_t current_count{0};
    std::size_t new_grants{0};
    std::size_t suspicious_grants{0};
    std::vector<DriftFinding> findings;
};

struct ScanOptions {
    std::uint32_t suspicious_threshold{55};
    bool json{false};
};

[[nodiscard]] std::string trim(std::string_view value);
[[nodiscard]] std::vector<std::string> split(std::string_view value, char separator);
[[nodiscard]] std::string lowercase(std::string_view value);
[[nodiscard]] bool contains_icase(std::string_view haystack, std::string_view needle);

} // namespace hexdrift
