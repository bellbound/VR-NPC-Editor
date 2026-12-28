#include "oskin/OskinBridge.h"

#include <spdlog/spdlog.h>

#include "external/oskin/OSkinAPI.h"

namespace NPCEditor::Oskin {
    namespace {
        OSkin::API::IInterface* g_api = nullptr;
        std::string g_status = "not checked";

        class Names final : public OSkin::API::INameVisitor {
        public:
            void Visit(const char* name) override { list.emplace_back(name ? name : ""); }
            std::vector<std::string> list;
        };
    }

    void Initialize() {
        if (g_api) return;

        OSkin::API::RequestInterface request{};
        request.version = OSkin::API::InterfaceVersion::v2;
        request.oskinInterface = &g_api;
        SKSE::GetMessagingInterface()->Dispatch(OSkin::API::RequestInterface::type, &request,
                                                sizeof(request), "OSkin");

        g_status = g_api ? std::format("plugin API v{}", static_cast<uint32_t>(g_api->GetVersion()))
                         : "not installed, or older than 1.2.0";
        spdlog::info("OSkin: {}", g_status);
    }

    bool IsAvailable() { return g_api != nullptr; }
    const std::string& GetStatus() { return g_status; }

    bool IsSkinnable(RE::Actor* actor) { return g_api && actor && g_api->IsSkinnable(actor); }

    std::vector<std::string> GetSkinsFor(RE::Actor* actor) {
        Names names;
        if (g_api && actor) g_api->GetSkinsFor(actor, names);
        return std::move(names.list);
    }

    std::string GetSkin(RE::Actor* actor) {
        Names names;
        if (g_api && actor) g_api->GetSkin(actor, names);
        return names.list.empty() ? std::string{} : names.list.front();
    }

    bool IsPicked(RE::Actor* actor) { return g_api && actor && g_api->IsSkinPickedByHand(actor); }

    bool SetSkin(RE::Actor* actor, const std::string& skin) {
        if (!g_api || !actor) return false;
        const bool done = g_api->SetSkin(actor, skin.c_str());
        if (!done) spdlog::warn("OSkin: would not give '{}' to '{}'", skin, actor->GetName());
        return done;
    }

    void FollowRules(RE::Actor* actor) {
        if (g_api && actor) g_api->FollowRules(actor);
    }
}
