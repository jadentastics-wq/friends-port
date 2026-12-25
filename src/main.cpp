#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto screen = CCDirector::get()->getWinSize();
        for (int i = 0; i < 4; i++) {
            auto icon = SimplePlayer::create(i + 1);
            icon->setPosition(ccp(screen.width * (0.14f + 0.24f * i), 28.f));
            icon->runAction(CCRepeatForever::create(CCRotateBy::create(1.5f, 360.f)));
            this->addChild(icon, 100);
        }
        return true;
    }
};
