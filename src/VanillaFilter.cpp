#include "VanillaActions.hpp"

#include <Geode/modify/GJKeybindManager.hpp>
#include <algorithm>

using namespace geode::prelude;

// Strip the actions this mod handles out of the vanilla key -> action lookup,
// so e.g. the vanilla "W moves object up" binding doesn't fire alongside
// whatever key the player bound to "Move Object Up" in this mod.
class $modify(GJKeybindManager) {
    $override std::vector<int> actionsForKey(enumKeyCodes key, bool ctrl, bool alt, bool shift) {
        auto actions = GJKeybindManager::actionsForKey(key, ctrl, alt, shift);

        // Escape always keeps its vanilla behaviour (pausing, closing menus)
        if (key == KEY_Escape) {
            return actions;
        }

        auto const& handled = custom_keybinds::handledVanillaActions();
        std::erase_if(actions, [&](int action) { return handled.contains(action); });
        return actions;
    }
};
