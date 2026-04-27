#include "hexdrift/parser.hpp"

#include <fstream>
#include <sstream>

namespace hexdrift {
namespace {

[[nodiscard]] Grant parse_line(const std::string& line, std::size_t line_no, const std::string& label) {
    const auto parts = split(line, '|');
    if (parts.size() != 6) {
        std::ostringstream message;
        message << label << ':' << line_no << ": expected 6 pipe-separated fields, got " << parts.size();
        throw ParseError(message.str());
    }

    Grant grant{};
    grant.user = trim(parts[0]);
    grant.tenant = trim(parts[1]);
    grant.resource = trim(parts[2]);
    grant.role = trim(parts[3]);
    grant.source = trim(parts[4]);
    grant.granted_at = trim(parts[5]);

    if (grant.user.empty() || grant.tenant.empty() || grant.resource.empty() || grant.role.empty()) {
        std::ostringstream message;
        message << label << ':' << line_no << ": empty required field";
        throw ParseError(message.str());
    }

    return grant;
}

} // namespace

Dataset parse_stream(std::istream& input, const std::string& label) {
    Dataset dataset{};
    std::string line;
    std::size_t line_no = 0;

    while (std::getline(input, line)) {
        ++line_no;
        const auto cleaned = trim(line);
        if (cleaned.empty() || cleaned[0] == '#') {
            continue;
        }
        dataset.grants.push_back(parse_line(cleaned, line_no, label));
    }

    return dataset;
}

Dataset parse_file(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        throw ParseError("unable to open file: " + path);
    }
    return parse_stream(input, path);
}

} // namespace hexdrift
