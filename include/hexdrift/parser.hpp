#pragma once

#include <istream>
#include <string>

#include "hexdrift/model.hpp"

namespace hexdrift {

class ParseError : public std::runtime_error {
  public:
    using std::runtime_error::runtime_error;
};

[[nodiscard]] Dataset parse_stream(std::istream& input, const std::string& label);
[[nodiscard]] Dataset parse_file(const std::string& path);

} // namespace hexdrift
