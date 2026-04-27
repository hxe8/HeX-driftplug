#include "hexdrift/format.hpp"

#include <iomanip>
#include <sstream>

namespace hexdrift {
namespace {

[[nodiscard]] std::string json_escape(const std::string& value) {
    std::ostringstream out;
    for (char ch : value) {
        switch (ch) {
        case '\\':
            out << "\\\\";
            break;
        case '"':
            out << "\\\"";
            break;
        case '\n':
            out << "\\n";
            break;
        case '\r':
            out << "\\r";
            break;
        case '\t':
            out << "\\t";
            break;
        default:
            out << ch;
            break;
        }
    }
    return out.str();
}

[[nodiscard]] std::string band(std::uint32_t score) {
    if (score >= 85) {
        return "critical";
    }
    if (score >= 70) {
        return "high";
    }
    if (score >= 55) {
        return "elevated";
    }
    return "low";
}

} // namespace

std::string format_text(const DriftReport& report, const ScanOptions&) {
    std::ostringstream out;

    out << "hexdrift :: entitlement drift review\n";
    out << "-------------------------------------\n";
    out << "baseline grants : " << report.baseline_count << '\n';
    out << "current grants  : " << report.current_count << '\n';
    out << "new grants      : " << report.new_grants << '\n';
    out << "flagged grants  : " << report.suspicious_grants << "\n\n";

    if (report.findings.empty()) {
        out << "no suspicious drift above threshold\n";
        return out.str();
    }

    for (const auto& finding : report.findings) {
        out << '[' << std::setw(3) << finding.score << "] " << band(finding.score) << "  "
            << finding.grant.tenant << " :: " << finding.grant.user << " -> " << finding.grant.role
            << " @ " << finding.grant.resource << '\n';
        out << "      source: " << finding.grant.source << " | granted_at: " << finding.grant.granted_at << '\n';
        out << "      reasons: ";
        for (std::size_t i = 0; i < finding.reasons.size(); ++i) {
            if (i != 0) {
                out << ", ";
            }
            out << finding.reasons[i];
        }
        out << "\n\n";
    }

    return out.str();
}

std::string format_json(const DriftReport& report) {
    std::ostringstream out;
    out << "{\n";
    out << "  \"baseline_count\": " << report.baseline_count << ",\n";
    out << "  \"current_count\": " << report.current_count << ",\n";
    out << "  \"new_grants\": " << report.new_grants << ",\n";
    out << "  \"suspicious_grants\": " << report.suspicious_grants << ",\n";
    out << "  \"findings\": [\n";

    for (std::size_t i = 0; i < report.findings.size(); ++i) {
        const auto& finding = report.findings[i];
        out << "    {\n";
        out << "      \"tenant\": \"" << json_escape(finding.grant.tenant) << "\",\n";
        out << "      \"user\": \"" << json_escape(finding.grant.user) << "\",\n";
        out << "      \"resource\": \"" << json_escape(finding.grant.resource) << "\",\n";
        out << "      \"role\": \"" << json_escape(finding.grant.role) << "\",\n";
        out << "      \"source\": \"" << json_escape(finding.grant.source) << "\",\n";
        out << "      \"granted_at\": \"" << json_escape(finding.grant.granted_at) << "\",\n";
        out << "      \"score\": " << finding.score << ",\n";
        out << "      \"reasons\": [";
        for (std::size_t j = 0; j < finding.reasons.size(); ++j) {
            if (j != 0) {
                out << ", ";
            }
            out << '"' << json_escape(finding.reasons[j]) << '"';
        }
        out << "]\n";
        out << "    }";
        if (i + 1 != report.findings.size()) {
            out << ',';
        }
        out << '\n';
    }

    out << "  ]\n";
    out << "}\n";
    return out.str();
}

} // namespace hexdrift
