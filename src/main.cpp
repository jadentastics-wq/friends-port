#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <cstdlib>
#include <cmath>

using namespace geode::prelude;

// one friend: drifts around, spins and bounces off the screen edges
class Friend : public CCNode {
    float m_vx = 0.f, m_vy = 0.f, m_spin = 0.f;

public:
    static Friend* create(CCSprite* face) {
        auto node = new Friend();
        if (node->init()) {
            node->autorelease();
            node->addChild(face);
            node->m_vx = (std::rand() % 2 ? 1.f : -1.f) * (50 + std::rand() % 60);
            node->m_vy = (std::rand() % 2 ? 1.f : -1.f) * (40 + std::rand() % 50);
            node->m_spin = (std::rand() % 2 ? 1.f : -1.f) * 120.f;
            node->scheduleUpdate();
            return node;
        }
        delete node;
        return nullptr;
    }

    void update(float dt) override {
        auto screen = CCDirector::get()->getWinSize();
        float x = this->getPositionX() + m_vx * dt;
        float y = this->getPositionY() + m_vy * dt;
        if (x < 20.f) m_vx = std::abs(m_vx);
        if (x > screen.width - 20.f) m_vx = -std::abs(m_vx);
        if (y < 20.f) m_vy = std::abs(m_vy);
        if (y > screen.height - 20.f) m_vy = -std::abs(m_vy);
        this->setPosition(ccp(x, y));
        this->setRotation(this->getRotation() + m_spin * dt);
    }
};

// add the difficulty face friends
static void addFriends(CCNode* parent) {
    // Easy, Normal, Hard, Harder, Insane, Demon
    char const* faces[] = {
        "diffIcon_01_btn_001.png", "diffIcon_02_btn_001.png",
        "diffIcon_03_btn_001.png", "diffIcon_04_btn_001.png",
        "diffIcon_05_btn_001.png", "diffIcon_06_btn_001.png"
    };
    auto screen = CCDirector::get()->getWinSize();
    float scale = Mod::get()->getSettingValue<double>("friend-scale");

    int count = static_cast<int>(Mod::get()->getSettingValue<int64_t>("friends-count"));

    for (int i = 0; i < count; i++) {
        auto face = CCSprite::createWithSpriteFrameName(faces[std::rand() % 6]);
        if (!face) continue;
        face->setScale(scale);

        auto buddy = Friend::create(face);
        buddy->setPosition(ccp(
            20.f + std::rand() % static_cast<int>(screen.width - 40.f),
            20.f + std::rand() % static_cast<int>(screen.height - 40.f)
        ));
        parent->addChild(buddy, 100);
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
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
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
