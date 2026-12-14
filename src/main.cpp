#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <random>

using namespace geode::prelude;

static bool g_popupOpen = false;

bool rollChance() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    // SET TO 1 FOR TESTING (100% chance on first jump/death).
    // Change 1 to 100 once you see it work!
    static std::uniform_int_distribution<> dist(1, 1);
    return dist(gen) == 1;
}

class BirthdayPopupDelegate : public FLAlertLayerProtocol {
public:
    void FLAlert_Clicked(FLAlertLayer* layer, bool btn2) override {
        g_popupOpen = false;
        CCDirector::sharedDirector()->getScheduler()->setTimeScale(1.0f);

        auto pl = PlayLayer::get();
        if (!pl) return;

        if (!btn2) {
            pl->removeAllCheckpoints();
            if (pl->m_player1) {
                pl->destroyPlayer(pl->m_player1, nullptr);
            }
            pl->resetLevelFromStart();
        }
    }
};

static BirthdayPopupDelegate g_delegate;

void triggerBirthdayPopup() {
    if (g_popupOpen) return;

    auto pl = PlayLayer::get();
    if (!pl) return;

    g_popupOpen = true;
    CCDirector::sharedDirector()->getScheduler()->setTimeScale(0.0f);

    auto alert = FLAlertLayer::create(
        &g_delegate,
        "Cynthia's 20th Birthday!",
        "Do you want to join my birthday?",
        "No",
        "Yes"
    );
    alert->show();
}

// Hook touch/button presses reliably on Android & PC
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
