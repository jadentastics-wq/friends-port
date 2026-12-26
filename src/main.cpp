#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <cstdlib>
#include <cmath>

using namespace geode::prelude;

// one friend: walks along the floor (or all four sides), sometimes stopping or turning
class Friend : public CCNode {
    float m_distance = 0.f, m_direction = 1.f, m_speed = 40.f;
    float m_time = 0.f, m_wait = 0.f, m_next = 2.f, m_edge = 18.f;

public:
    static Friend* create(CCSprite* face, float scale) {
        auto node = new Friend();
        if (node->init()) {
            node->autorelease();
            node->addChild(face);
            node->m_edge = 18.f * scale;
            node->m_distance = std::rand() % 2000;
            node->m_direction = std::rand() % 2 ? 1.f : -1.f;
            node->m_speed = 30.f + std::rand() % 35;
            node->scheduleUpdate();
            node->update(0.f);
            return node;
        }
        delete node;
        return nullptr;
    }

    void update(float dt) override {
        // now and then stop for a moment or turn around
        m_next -= dt;
        if (m_next <= 0.f) {
            m_next = 1.5f + std::rand() % 4;
            if (std::rand() % 3 == 0) m_wait = .5f + (std::rand() % 10) / 10.f;
            if (std::rand() % 3 == 0) m_direction = -m_direction;
        }
        if (m_wait > 0.f) {
            m_wait -= dt;
        } else {
            m_distance += m_direction * m_speed * dt;
            m_time += dt;
        }

        auto screen = CCDirector::get()->getWinSize();
        float w = screen.width - m_edge * 2, h = screen.height - m_edge * 2;
        float step = std::abs(std::sin(m_time * 9.f)) * 3.f; // little footsteps
        float sway = std::sin(m_time * 9.f) * 8.f;           // waddle

        if (!Mod::get()->getSettingValue<bool>("walk-on-walls")) {
            // walk back and forth on the floor
            float d = std::fmod(m_distance, w * 2);
            if (d < 0) d += w * 2;
            float x = d < w ? d : w * 2 - d;
            this->setPosition(ccp(m_edge + x, m_edge + step));
            this->setRotation(sway);
            return;
        }

        // walk around the whole screen: floor, right wall, ceiling, left wall
        float around = (w + h) * 2;
        float d = std::fmod(m_distance, around);
        if (d < 0) d += around;
        CCPoint pos;
        float turn;
        if (d < w) { pos = ccp(d, step); turn = 0.f; }
        else if (d < w + h) { pos = ccp(w - step, d - w); turn = -90.f; }
        else if (d < w * 2 + h) { pos = ccp(w - (d - w - h), h - step); turn = 180.f; }
        else { pos = ccp(step, h - (d - w * 2 - h)); turn = 90.f; }
        this->setPosition(pos + ccp(m_edge, m_edge));
        this->setRotation(turn + sway);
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

        auto buddy = Friend::create(face, scale);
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
