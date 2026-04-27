#include <cassert>
#include <sstream>

#include "hexdrift/engine.hpp"
#include "hexdrift/parser.hpp"

int main() {
    std::istringstream baseline_input(
        "alice|tenant-a|dev/api|reader|iam-sync|2026-01-01\n"
        "svc-billing|tenant-a|prod/billing|reader|iam-sync|2026-01-01\n");

    std::istringstream current_input(
        "alice|tenant-a|dev/api|reader|iam-sync|2026-01-01\n"
        "svc-billing|tenant-a|prod/billing|reader|iam-sync|2026-01-01\n"
        "svc-billing|tenant-a|prod/payment*|prod-admin|manual-override|2026-02-09\n");

    const auto baseline = hexdrift::parse_stream(baseline_input, "baseline");
    const auto current = hexdrift::parse_stream(current_input, "current");
    const auto report = hexdrift::analyze(baseline, current, hexdrift::ScanOptions{});

    assert(report.new_grants == 1);
    assert(report.suspicious_grants == 1);
    assert(!report.findings.empty());
    assert(report.findings.front().score >= 55);
    return 0;
}
