#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

#include "VanillaActions.hpp"

using namespace geode::prelude;
using custom_keybinds::action;

struct $modify(EditorPauseLayer) {
    static void onModify(auto& self) {
        (void)self.setHookPriority("EditorPauseLayer::keyDown", Priority::Late);
    }

    void customSetup() {
        EditorPauseLayer::customSetup();

        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), "unpause-level"),
            [this](Keybind const& id, bool down, bool repeat, double timestamp) {
                // fix for spacebar crash on mac (robtop use after free)
                auto ref = Ref(this);
                if (!repeat && down) {
                    this->onResume(nullptr);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            }
        );
    }

    void keyDown(enumKeyCodes key, double timestamp) {
        if (key == enumKeyCodes::KEY_Escape) {
            EditorPauseLayer::keyDown(key, timestamp);
        }
    }
};

struct $modify(EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel))
            return false;

        Loader::get()->queueInMainThread([this, lel] {
            // jump keybinds are handled in UILayer.cpp
            this->defineKeybind("move-left-p1", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Left), down, false, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("move-right-p1", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Right), down, false, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("move-left-p2", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Left), down, true, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("move-right-p2", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Right), down, true, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("build-mode", [this](double timestamp) {
                this->editorAction(GJActionID::CreateMode, timestamp);
            });
            this->defineKeybind("edit-mode", [this](double timestamp) {
                this->editorAction(GJActionID::EditMode, timestamp);
            });
            this->defineKeybind("delete-mode", [this](double timestamp) {
                this->editorAction(GJActionID::DeleteMode, timestamp);
            });
            this->defineKeybind("rotate-ccw", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::RotateCCW, timestamp);
            });
            this->defineKeybind("rotate-cw", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::RotateCW, timestamp);
            });
            this->defineKeybind("flip-x", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::FlipX, timestamp);
            });
            this->defineKeybind("flip-y", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::FlipY, timestamp);
            });
            this->defineKeybind("delete", [this](double timestamp) {
                this->editorAction(GJActionID::DeleteSelected, timestamp);
            });
            this->defineKeybind("undo", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::Undo, timestamp);
            });
            this->defineKeybind("redo", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::Redo, timestamp);
            });
            this->defineKeybind("deselect-all", [this](double timestamp) {
                this->editorAction(GJActionID::DeselectAll, timestamp);
            });
            this->defineKeybind("copy", [this](double timestamp) {
                this->editorAction(GJActionID::Copy, timestamp);
            });
            this->defineKeybind("paste", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::Paste, timestamp);
            });
            this->defineKeybind("copy-paste", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::Duplicate, timestamp);
            });
            this->defineKeybind("toggle-rotate", [this](double timestamp) {
                this->editorAction(GJActionID::Rotate, timestamp);
            });
            this->defineKeybind("toggle-transform", [this](double timestamp) {
                this->editorAction(GJActionID::Transform, timestamp);
            });
            this->defineKeybind("toggle-free-move", [this](double timestamp) {
                this->editorAction(GJActionID::FreeMove, timestamp);
            });
            this->defineKeybind("toggle-swipe", [this](double timestamp) {
                this->editorAction(GJActionID::Swipe, timestamp);
            });
            this->defineKeybind("toggle-snap", [this](double timestamp) {
                this->editorAction(GJActionID::Snap, timestamp);
            });
            this->defineKeybind("playtest", [this](double timestamp) {
                this->editorAction(GJActionID::Playtest, timestamp);
            });
            this->defineKeybind("playback-music", [this](double timestamp) {
                EditorUI::onPlayback(nullptr);
            });
            this->defineKeybind("prev-build-tab", [this](bool repeat, double timestamp) {
                // not passthrough because this is different from vanilla
                auto t = m_selectedTab - 1;
                if (t < 0) {
                    t = m_tabsArray->count() - 1;
                }
                this->selectBuildTab(t);
            });
            this->defineKeybind("next-build-tab", [this](bool repeat, double timestamp) {
                // not passthrough because this is different from vanilla
                auto t = m_selectedTab + 1;
                if (t > static_cast<int>(m_tabsArray->count() - 1)) {
                    t = 0;
                }
                this->selectBuildTab(t);
            });
            this->defineKeybind("next-layer", [this](bool repeat, double timestamp) {
                this->onGroupUp(nullptr);
            });
            this->defineKeybind("prev-layer", [this](bool repeat, double timestamp) {
                this->onGroupDown(nullptr);
            });
            this->defineKeybind("scroll-up", [this](bool repeat, double timestamp) {
                this->moveGamelayer({ .0f, 10.f });
            });
            this->defineKeybind("scroll-down", [this](bool repeat, double timestamp) {
                this->moveGamelayer({ .0f, -10.f });
            });
            this->defineKeybind("zoom-in", [this](bool repeat, double timestamp) {
                this->zoomIn(nullptr);
            });
            this->defineKeybind("zoom-out", [this](bool repeat, double timestamp) {
                this->zoomOut(nullptr);
            });
            this->defineKeybind("move-obj-left", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::MoveLeft, timestamp);
            });
            this->defineKeybind("move-obj-right", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::MoveRight, timestamp);
            });
            this->defineKeybind("move-obj-up", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::MoveUp, timestamp);
            });
            this->defineKeybind("move-obj-down", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::MoveDown, timestamp);
            });
            this->defineKeybind("move-obj-left-small", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::MoveLeftSmall, timestamp);
            });
            this->defineKeybind("move-obj-right-small", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::MoveRightSmall, timestamp);
            });
            this->defineKeybind("move-obj-up-small", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::MoveUpSmall, timestamp);
            });
            this->defineKeybind("move-obj-down-small", [this](bool repeat, double timestamp) {
                this->editorAction(GJActionID::MoveDownSmall, timestamp);
            });
            this->defineKeybind("lock-preview", [this](double timestamp) {
                this->editorAction(GJActionID::PreviewLock, timestamp);
            });
            this->defineKeybind("unlock-preview", [this](double timestamp) {
                this->editorAction(GJActionID::PreviewUnlock, timestamp);
            });
            this->defineKeybind("toggle-preview-mode", [this](double timestamp) {
                this->editorAction(GJActionID::PreviewMode, timestamp);
            });
            this->defineKeybind("toggle-particle-icons", [this](double timestamp) {
                this->editorAction(GJActionID::ParticleIcons, timestamp);
            });
            this->defineKeybind("toggle-editor-hitboxes", [this](double timestamp) {
                this->editorAction(GJActionID::ShowHitboxes, timestamp);
            });
            this->defineKeybind("toggle-hide-invisible", [this](double timestamp) {
                this->editorAction(GJActionID::HideInvisible, timestamp);
            });
            this->defineKeybind("toggle-link-controls", [this](double timestamp) {
                this->editorAction(GJActionID::LinkMode, timestamp);
            });
            this->defineKeybind("toggle-trace-in", [this](double timestamp) {
                this->editorAction(GJActionID::TraceIn, timestamp);
            });
            this->defineKeybind("toggle-trace-out", [this](double timestamp) {
                this->editorAction(GJActionID::TraceOut, timestamp);
            });
            for (size_t i = 0; i < 10; i += 1) {
                auto save = static_cast<GJActionID>(action(GJActionID::SavePos0) + i);
                auto load = static_cast<GJActionID>(action(GJActionID::LoadPos0) + i);
                this->defineKeybind(fmt::format("save-editor-position-{}", i), [this, save](double timestamp) {
                    this->editorAction(save, timestamp);
                });
                this->defineKeybind(fmt::format("load-editor-position-{}", i), [this, load](double timestamp) {
                    this->editorAction(load, timestamp);
                });
            }
            this->defineKeybind("pan-editor", [this, lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode != PlaybackMode::Playing) {
                    // the vanilla "Spacebar" action is a held modifier, so it
                    // needs both the press and the release
                    this->handleAction(action(GJActionID::Spacebar), down, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
         });

        return true;
    }

    // popups are frequently in use, and we don't want keybinds to interfere with them
    bool isTopLevel() {
        if (CCIMEDispatcher::sharedDispatcher()->hasDelegate()) return false;

        if (auto handler = static_cast<CCKeyboardHandler*>(CCKeyboardDispatcher::get()->m_pHandlers->lastObject())) {
            // fix the pointer for comparison
            return static_cast<CCKeyboardDelegate*>(this) == handler->m_pDelegate;
        }

        return true;
    }

    void defineKeybind(std::string id, CopyableFunction<bool(bool, bool, double)> callback) {
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), std::move(id)),
            [callback = std::move(callback), this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                if (!isTopLevel()) return false;
                return callback(down, repeat, timestamp);
            }
        );
    }

    void defineKeybind(std::string id, CopyableFunction<void(bool, double)> callback) {
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), std::move(id)),
            [callback = std::move(callback), this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                if (down) {
                    if (!isTopLevel()) return ListenerResult::Propagate;

                    callback(repeat, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            }
        );
    }

    void defineKeybind(std::string id, CopyableFunction<void(double)> callback) {
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), std::move(id)),
            [callback = std::move(callback), this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                if (!repeat && down) {
                    if (!isTopLevel()) return ListenerResult::Propagate;

                    callback(timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            }
        );
    }

    // Run a vanilla 2.209 editor action (press + release, like the game's own
    // keybind dispatcher does)
    void editorAction(GJActionID id, double timestamp) {
        this->handleAction(action(id), true, timestamp);
        this->handleAction(action(id), false, timestamp);
    }
};
