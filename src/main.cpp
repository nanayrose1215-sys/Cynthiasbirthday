#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <random>

using namespace geode::prelude;

static bool g_popupOpen = false;

bool rollChance() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    // SET TO 1 FOR TESTING (100% chance). Change to 100 for 1% once confirmed!
    static std::uniform_int_distribution<> dist(1, 100);
    return dist(gen) == 1;
}

void resumeFromBirthdayPopup(bool accepted) {
    g_popupOpen = false;

    auto pl = PlayLayer::get();
    if (!pl) return;

    // Close the pause menu layer if it was opened
    if (auto pauseLayer = CCDirector::sharedDirector()->getRunningScene()->getChildByType<PauseLayer>(0)) {
        pauseLayer->onResume(nullptr);
    } else {
        pl->resume();
    }

    if (!accepted) {
        // Clicked "No": clear checkpoints, kill player, and restart from 0%
        pl->removeAllCheckpoints();
        if (pl->m_player1) {
            pl->destroyPlayer(pl->m_player1, nullptr);
        }
        pl->resetLevelFromStart();
    }
}

void triggerBirthdayPopup() {
    if (g_popupOpen) return;

    auto pl = PlayLayer::get();
    if (!pl) return;

    g_popupOpen = true;

    // Pause gameplay cleanly without freezing Cocos2d UI animations
    pl->pauseGame(false);

    // Show the popup on the next frame so it sits cleanly on top of PauseLayer
    Loader::get()->queueInMainThread([]() {
        auto popup = geode::createQuickPopup(
            "Cynthia's 20th Birthday!",
            "Do you want to join my birthday?",
            "No", "Yes",
            [](auto, bool btn2) {
                resumeFromBirthdayPopup(btn2);
            },
            false
        );
        popup->m_scene = CCDirector::sharedDirector()->getRunningScene();
        popup->show();
    });
}

// Hook jump/touch input
class $modify(BirthdayGameLayer, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);

        if (down && isPlayer1 && button == 1 && PlayLayer::get()) {
            if (rollChance()) {
                triggerBirthdayPopup();
            }
        }
    }
};

// Hook dying
class $modify(BirthdayPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* obj) {
        PlayLayer::destroyPlayer(player, obj);

        if (player == m_player1 && rollChance()) {
            triggerBirthdayPopup();
        }
    }
};
