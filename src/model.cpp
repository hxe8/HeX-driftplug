#include "hexdrift/model.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace hexdrift {

std::string Grant::key() const {
    return tenant + "\x1f" + user + "\x1f" + resource + "\x1f" + role;
}

std::string trim(std::string_view value) {
    std::size_t first = 0;
    while (first < value.size() && std::isspace(static_cast<unsigned char>(value[first])) != 0) {
        ++first;
    }

    std::size_t last = value.size();
    while (last > first && std::isspace(static_cast<unsigned char>(value[last - 1])) != 0) {
        --last;
    }

    return std::string{value.substr(first, last - first)};
}

std::vector<std::string> split(std::string_view value, char separator) {
    std::vector<std::string> parts;
    std::string current;
    current.reserve(value.size());

    for (char ch : value) {
        if (ch == separator) {
            parts.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    parts.push_back(current);
    return parts;
}

std::string lowercase(std::string_view value) {
    std::string out;
    out.reserve(value.size());
    for (char ch : value) {
        out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
    }
    return out;
}

bool contains_icase(std::string_view haystack, std::string_view needle) {
    const std::string left = lowercase(haystack);
    const std::string right = lowercase(needle);
    return left.find(right) != std::string::npos;
}

} // namespace hexdrift
