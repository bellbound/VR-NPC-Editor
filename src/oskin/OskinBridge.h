#pragma once

#include <string>
#include <vector>

// Thin wrapper over OSkin NG's plugin API (v2). The interface is valid from the
// handshake until the game exits; OSkin has no unready phase like OBody's.
namespace NPCEditor::Oskin {
    // Call once, at kPostPostLoad.
    void Initialize();

    bool IsAvailable();
    const std::string& GetStatus();

    // False for children, creatures and preview copies.
    bool IsSkinnable(RE::Actor* actor);

    // The skins that fit the actor's sex and body, in OSkin's menu order.
    std::vector<std::string> GetSkinsFor(RE::Actor* actor);

    // Empty when the actor wears the game's skin, or when the rules only gave them parts.
    std::string GetSkin(RE::Actor* actor);

    // Picked in a menu rather than given by OSkin's rules.
    bool IsPicked(RE::Actor* actor);

    // An empty name gives them the game's skin. OSkin keeps the pick in the save.
    bool SetSkin(RE::Actor* actor, const std::string& skin);

    // Drops the pick, so the rules decide again.
    void FollowRules(RE::Actor* actor);
}
