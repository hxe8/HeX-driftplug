#include "hexdrift/score.hpp"

#include <array>
#include <string_view>

namespace hexdrift {
namespace {

[[nodiscard]] bool role_is_privileged(std::string_view role) {
    static constexpr std::array<std::string_view, 9> privileged = {
        "admin", "root", "owner", "superuser", "write-all", "security-admin", "ops-admin", "breakglass", "prod-admin"};

    for (const auto item : privileged) {
        if (contains_icase(role, item)) {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool source_is_weak(std::string_view source) {
    static constexpr std::array<std::string_view, 8> weak = {
        "manual", "legacy", "temp", "migration", "script", "unknown", "override", "hotfix"};

    for (const auto item : weak) {
        if (contains_icase(source, item)) {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool resource_is_sensitive(std::string_view resource) {
    static constexpr std::array<std::string_view, 10> sensitive = {
        "prod", "payment", "vault", "iam", "secret", "billing", "customer", "identity", "admin", "deploy"};

    for (const auto item : sensitive) {
        if (contains_icase(resource, item)) {
            return true;
        }
    }
    return false;
}

} // namespace

ScoreBreakdown score_grant(const Grant& grant) {
    ScoreBreakdown score{};

    if (role_is_privileged(grant.role)) {
        score.value += 35;
        score.reasons.emplace_back("privileged-role");
    }

    if (resource_is_sensitive(grant.resource)) {
        score.value += 25;
        score.reasons.emplace_back("sensitive-resource");
    }

    if (source_is_weak(grant.source)) {
        score.value += 20;
        score.reasons.emplace_back("weak-source");
    }

    if (grant.resource.find('*') != std::string::npos) {
        score.value += 18;
        score.reasons.emplace_back("wildcard-scope");
    }

    if (contains_icase(grant.user, "svc-") || contains_icase(grant.user, "service")) {
        score.value += 8;
        score.reasons.emplace_back("service-identity");
    }

    if (contains_icase(grant.role, "debug") || contains_icase(grant.role, "support")) {
        score.value += 6;
        score.reasons.emplace_back("support-role");
    }

    if (score.value > 100) {
        score.value = 100;
    }

    return score;
}

} // namespace hexdrift
