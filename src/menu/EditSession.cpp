#include "menu/EditSession.h"

#include <spdlog/spdlog.h>

#include "dressup/UndressManager.h"
#include "obody/ObodyBridge.h"
#include "oskin/OskinBridge.h"
#include "overlay/OverlayHistory.h"

namespace NPCEditor {
    EditSession* EditSession::GetSingleton() {
        static EditSession instance;
        return &instance;
    }

    RE::Actor* EditSession::GetActor() const {
        auto actor = m_handle.get();
        return actor ? actor.get() : nullptr;
    }

    void EditSession::Begin(RE::Actor* actor) {
        if (!actor) return;

        // Switching editors re-enters here. Re-snapshotting would quietly make Undo mean
        // "since the switch", which is not what anyone pressing it expects.
        if (m_active && GetActor() == actor) return;

        if (m_active) End();

        m_handle = actor->GetHandle();
        m_active = true;
        m_changed = false;

        auto* base = actor->GetActorBase();
        m_weight = base ? base->weight : 0.0f;
        // Someone OBody has not seen yet has no preset, and Undo would have none to go back to.
        Obody::EnsureProcessed(actor);
        m_preset = Obody::GetAssignedPreset(actor);
        m_skinPicked = Oskin::IsPicked(actor);
        m_skin = Oskin::GetSkin(actor);

        SnapshotOverlays();

        spdlog::info("Session: opened on {:08X} ({}) - preset='{}' weight={:.0f} skin='{}'{} overlays={}",
                     actor->GetFormID(), actor->GetName(), m_preset, m_weight, m_skin,
                     m_skinPicked ? " (picked)" : "", m_overlays.size());
    }

    void EditSession::SnapshotOverlays() {
        m_overlays.clear();
        auto* actor = GetActor();
        if (!m_active || !actor) return;

        auto* state = Overlay::StateManager::GetSingleton();
        state->SyncFromActor(actor);
        if (const auto* actorState = state->Find(actor)) m_overlays = actorState->applied;
    }

    void EditSession::End() {
        if (!m_active) return;

        // Always, regardless of Undo: undressing is how you see the body while editing,
        // never something to leave an NPC standing in.
        auto* undress = UndressManager::GetSingleton();
        for (RE::Actor* actor : {GetActor(), static_cast<RE::Actor*>(RE::PlayerCharacter::GetSingleton())}) {
            if (actor && undress->IsUndressed(actor)) {
                spdlog::info("Session: redressing {:08X} on close", actor->GetFormID());
                undress->Redress(actor);
            }
        }

        spdlog::debug("Session: closed (changed={})", m_changed);

        m_active = false;
        m_changed = false;
        m_preset.clear();
        m_overlays.clear();
        m_handle = {};
    }

    void EditSession::NoteChange(const char* what) {
        if (!m_active) return;
        if (!m_changed) spdlog::debug("Session: first change ({}), Undo is now offered", what);
        m_changed = true;
    }

    void EditSession::Undo() {
        auto* actor = GetActor();
        if (!m_active || !actor) return;

        spdlog::info("Session: undoing everything since open on {:08X}", actor->GetFormID());

        // Left alone when they did not change: an overlay from another mod has no tint on
        // record, so writing it again would repaint it in its pack's colour.
        const auto now = Overlay::History::Capture(actor);
        if (now != m_overlays) {
            spdlog::info("Session: overlays {} -> {}", now.size(), m_overlays.size());
            Overlay::History::Restore(actor, m_overlays);
        }

        // Weight before the preset, so the single 3D reset below covers both.
        auto* base = actor->GetActorBase();
        const bool weightChanged = base && base->weight != m_weight;
        if (weightChanged) {
            spdlog::info("Session: weight {:.0f} -> {:.0f}", base->weight, m_weight);
            base->weight = m_weight;
            actor->DoReset3D(true);
        }

        // An empty name takes the preset off again.
        if (weightChanged ? !m_preset.empty() : Obody::GetAssignedPreset(actor) != m_preset) {
            spdlog::info("Session: restoring preset '{}'", m_preset);
            Obody::ApplyPreset(actor, m_preset);
        } else if (weightChanged) {
            // No preset to reapply, but the reset above dropped the morphs.
            Obody::ReapplyMorphs(actor);
        }

        if (Oskin::IsPicked(actor) != m_skinPicked || Oskin::GetSkin(actor) != m_skin) {
            spdlog::info("Session: restoring skin '{}'{}", m_skin, m_skinPicked ? "" : " (by OSkin's rules)");
            if (m_skinPicked) {
                Oskin::SetSkin(actor, m_skin);
            } else {
                Oskin::FollowRules(actor);
            }
        }

        m_changed = false;
    }
}
