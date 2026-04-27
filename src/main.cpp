#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "hexdrift/engine.hpp"
#include "hexdrift/format.hpp"
#include "hexdrift/parser.hpp"

namespace {

void print_usage() {
    std::cout
        << "hexdrift :: deterministic entitlement drift engine\n\n"
        << "usage:\n"
        << "  hexdrift scan --baseline baseline.hxd --current current.hxd [--json] [--threshold N]\n\n"
        << "input format:\n"
        << "  user|tenant|resource|role|source|granted_at\n";
}

[[nodiscard]] std::string read_flag(const std::vector<std::string>& args, const std::string& flag) {
    for (std::size_t i = 0; i + 1 < args.size(); ++i) {
        if (args[i] == flag) {
            return args[i + 1];
        }
    }
    return {};
}

[[nodiscard]] bool has_flag(const std::vector<std::string>& args, const std::string& flag) {
    for (const auto& item : args) {
        if (item == flag) {
            return true;
        }
    }
    return false;
}

} // namespace

int main(int argc, char** argv) {
    try {
        std::vector<std::string> args(argv + 1, argv + argc);
        if (args.empty() || args[0] == "-h" || args[0] == "--help") {
            print_usage();
            return 0;
        }

        if (args[0] != "scan") {
            throw std::runtime_error("unknown command: " + args[0]);
        }

        const auto baseline_path = read_flag(args, "--baseline");
        const auto current_path = read_flag(args, "--current");
        if (baseline_path.empty() || current_path.empty()) {
            throw std::runtime_error("both --baseline and --current are required");
        }

        hexdrift::ScanOptions options{};
        options.json = has_flag(args, "--json");
        const auto threshold_text = read_flag(args, "--threshold");
        if (!threshold_text.empty()) {
            const int parsed = std::stoi(threshold_text);
            if (parsed < 0 || parsed > 100) {
                throw std::runtime_error("threshold must be in range 0..100");
            }
            options.suspicious_threshold = static_cast<std::uint32_t>(parsed);
        }

        const auto baseline = hexdrift::parse_file(baseline_path);
        const auto current = hexdrift::parse_file(current_path);
        const auto report = hexdrift::analyze(baseline, current, options);

        if (options.json) {
            std::cout << hexdrift::format_json(report);
        } else {
            std::cout << hexdrift::format_text(report, options);
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "hexdrift: " << error.what() << '\n';
        return 1;
    }
}
