#pragma once

// GD 2.209 replaced raw key handling with numbered "actions" that RobTop's
// GJKeybindManager resolves from key presses and then hands to
// UILayer / EditorUI / PauseLayer::handleAction.
//
// This mod used to work by faking the vanilla key press for each keybind
// (e.g. press Z to place a checkpoint). On 2.209 that no longer works reliably,
// because the fake key is looked up in the vanilla keybind table first. Instead
// we call handleAction with the vanilla action id directly, and stop the
// vanilla table from triggering the same actions so nothing fires twice.

#include <Geode/Enums.hpp>
#include <unordered_set>

namespace custom_keybinds {
    constexpr int action(GJActionID id) {
        return static_cast<int>(id);
    }

    // Every vanilla action this mod drives itself. Vanilla bindings for these
    // are ignored so only the keys set in this mod's settings trigger them.
    inline std::unordered_set<int> const& handledVanillaActions() {
        static std::unordered_set<int> const actions = [] {
            using enum GJActionID;
            std::unordered_set<int> set = {
                // gameplay
                action(Player1Jump), action(Player2Jump),
                action(Player1Left), action(Player1Right),
                action(Player2Left), action(Player2Right),
                action(PlaceCheckpoint), action(DeleteCheckpoint),
                action(Pause), action(Retry), action(FullReset),
                action(TogglePracticeHitboxes), action(TogglePracticeMode),

                // editor
                action(Undo), action(Redo), action(Copy), action(Paste),
                action(Duplicate), action(DeselectAll),
                action(CreateMode), action(EditMode), action(DeleteMode),
                action(ZoomIn), action(ZoomOut),
                action(MoveViewUp), action(MoveViewDown),
                action(DeleteSelected), action(Transform),
                action(FlipX), action(FlipY), action(RotateCCW), action(RotateCW),
                action(MoveLeft), action(MoveRight), action(MoveUp), action(MoveDown),
                action(MoveLeftSmall), action(MoveRightSmall),
                action(MoveUpSmall), action(MoveDownSmall),
                action(Rotate), action(FreeMove), action(Swipe), action(Snap),
                action(Playback), action(Playtest),
                action(PreviewLock), action(PreviewUnlock), action(PreviewMode),
                action(ParticleIcons), action(ShowHitboxes), action(HideInvisible),
                action(LinkMode), action(TraceIn), action(TraceOut),
                action(GroupUp), action(GroupDown),
                action(PrevBuildTab), action(NextBuildTab),
                action(Spacebar),
            };
            for (int i = 0; i < 10; i++) {
                set.insert(action(SavePos0) + i);
                set.insert(action(LoadPos0) + i);
            }
            return set;
        }();
        return actions;
    }
}
