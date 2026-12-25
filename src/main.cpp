#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <cstdlib>

using namespace geode::prelude;

// add four spinning, hopping cube friends along the bottom of the screen
static void addFriends(CCNode* parent) {
    auto screen = CCDirector::get()->getWinSize();
    auto gm = GameManager::get();
    float scale = Mod::get()->getSettingValue<double>("friend-scale");

    for (int i = 0; i < 4; i++) {
        auto spot = CCNode::create();
        spot->setPosition(ccp(screen.width * (.14f + .24f * i), 28.f));

        auto icon = SimplePlayer::create(1 + std::rand() % 40);
        icon->setColors(gm->colorForIdx(std::rand() % 40), gm->colorForIdx(std::rand() % 40));
        icon->setScale(scale * .8f);

        icon->runAction(CCRepeatForever::create(CCRotateBy::create(1.2f + i * .3f, 360.f)));
        icon->runAction(CCRepeatForever::create(
            CCJumpBy::create(.9f + i * .15f, ccp(0, 0), 16.f, 1)
        ));
        spot->addChild(icon);
        parent->addChild(spot, 100);
    }
}

class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        addFriends(this);
        return true;
    }
};

class $modify(PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        if (!Mod::get()->getSettingValue<bool>("disable-in-game")) addFriends(this);
        return true;
    }
};

class $modify(LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) return false;
        if (!Mod::get()->getSettingValue<bool>("disable-in-editor")) addFriends(this);
        return true;
    }
};
