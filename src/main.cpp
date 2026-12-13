#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <random>

using namespace geode::prelude;

static bool g_popupOpen = false;

bool rollOnePercent() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dist(1, 100);
    return dist(gen) == 1;
}

void triggerBirthdayPopup() {
    if (g_popupOpen) return;

    auto pl = PlayLayer::get();
    if (!pl) return;

    g_popupOpen = true;
    pl->pauseGame(false);

    geode::createQuickPopup(
        "Cynthia's 20th Birthday!",
        "Do you want to join my birthday?",
        "No", "Yes",
        [](auto, bool btn2) {
            g_popupOpen = false;
            auto pl = PlayLayer::get();
            if (!pl) return;

            if (btn2) {
                pl->resume();
            } else {
                pl->resume();
                pl->removeAllCheckpoints();
                if (pl->m_player1) {
                    pl->destroyPlayer(pl->m_player1, nullptr);
                }
                pl->resetLevelFromStart();
            }
        }
    );
}

class $modify(BirthdayPlayerObject, PlayerObject) {
    void pushButton(PlayerButton btn) {
        PlayerObject::pushButton(btn);

        if (btn == PlayerButton::Jump && PlayLayer::get() && this == PlayLayer::get()->m_player1) {
            if (rollOnePercent()) {
                triggerBirthdayPopup();
            }
        }
    }
};

class $modify(BirthdayPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* obj) {
        PlayLayer::destroyPlayer(player, obj);

        if (player == m_player1 && rollOnePercent()) {
            triggerBirthdayPopup();
        }
    }
};
