#include "hexdrift/engine.hpp"

#include "hexdrift/score.hpp"

#include <algorithm>
#include <unordered_map>
#include <unordered_set>

namespace hexdrift {
namespace {

using KeySet = std::unordered_set<std::string>;

[[nodiscard]] KeySet index_keys(const Dataset& dataset) {
    KeySet keys;
    keys.reserve(dataset.grants.size() * 2 + 1);
    for (const auto& grant : dataset.grants) {
        keys.insert(grant.key());
    }
    return keys;
}

} // namespace

DriftReport analyze(const Dataset& baseline, const Dataset& current, const ScanOptions& options) {
    DriftReport report{};
    report.baseline_count = baseline.grants.size();
    report.current_count = current.grants.size();

    const auto baseline_keys = index_keys(baseline);

    for (const auto& grant : current.grants) {
        if (baseline_keys.contains(grant.key())) {
            continue;
        }

        ++report.new_grants;
        const auto breakdown = score_grant(grant);
        if (breakdown.value < options.suspicious_threshold) {
            continue;
        }

        DriftFinding finding{};
        finding.grant = grant;
        finding.score = breakdown.value;
        finding.reasons = breakdown.reasons;
        report.findings.push_back(std::move(finding));
        ++report.suspicious_grants;
    }

    std::sort(report.findings.begin(), report.findings.end(), [](const DriftFinding& lhs, const DriftFinding& rhs) {
        if (lhs.score != rhs.score) {
            return lhs.score > rhs.score;
        }
        if (lhs.grant.tenant != rhs.grant.tenant) {
            return lhs.grant.tenant < rhs.grant.tenant;
        }
        if (lhs.grant.user != rhs.grant.user) {
            return lhs.grant.user < rhs.grant.user;
        }
        return lhs.grant.resource < rhs.grant.resource;
    });

    return report;
}

} // namespace hexdrift
