#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(CatPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* face = nullptr;
        CCLabelBMFont* speech = nullptr;
        bool angry = false;
        int deaths = 0;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        auto size = CCDirector::sharedDirector()->getWinSize();

        // The cat lives in the bottom right corner
        auto face = CCLabelBMFont::create("=^.^=", "bigFont.fnt");
        face->setAnchorPoint({ 1.f, 0.f });
        face->setPosition({ size.width - 10.f, 8.f });
        face->setScale(0.6f);
        this->addChild(face, 1000);

        auto speech = CCLabelBMFont::create("Don't disappoint me.", "chatFont.fnt");
        speech->setAnchorPoint({ 1.f, 0.f });
        speech->setPosition({ size.width - 10.f, 34.f });
        speech->setScale(0.8f);
        this->addChild(speech, 1000);

        m_fields->face = face;
        m_fields->speech = speech;
        return true;
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        PlayLayer::destroyPlayer(player, object);

        auto face = m_fields->face;
        auto speech = m_fields->speech;
        if (!face || !speech || m_fields->angry) return;
        if (!player || !player->m_isDead) return;

        m_fields->angry = true;
        m_fields->deaths++;
        int percent = this->getCurrentPercentInt();

        // The reaction depends on how far you got
        char const* mood = ">:3";
        char const* line = "";
        ccColor3B color = { 255, 140, 60 };

        if (percent >= 90) {
            mood = "O_O";
            line = "NO. WAY. You did NOT just do that.";
            color = { 255, 40, 40 };
        }
        else if (percent >= 60) {
            char const* lines[] = {
                "I was starting to believe in you!",
                "So close. I'm knocking your cup over.",
                "My nine lives can't take this."
            };
            mood = ">:C";
            line = lines[rand() % 3];
            color = { 255, 70, 70 };
        }
        else if (percent >= 20) {
            char const* lines[] = {
                "Seriously? That part?",
                "I've seen hairballs with more skill.",
                "Wake me up when you get good."
            };
            mood = "-_-";
            line = lines[rand() % 3];
        }
        else {
            char const* lines[] = {
                "That was fast. Impressive, really.",
                "Did you even press the button?",
                "Feed me instead. You're done."
            };
            line = lines[rand() % 3];
        }

        face->setString(mood);
        face->setColor(color);
        face->setScale(0.9f);
        speech->setString(line);

        // Angry shake
        face->runAction(CCRepeat::create(CCSequence::create(
            CCMoveBy::create(0.04f, { -5.f, 0.f }),
            CCMoveBy::create(0.04f, { 5.f, 0.f }),
            nullptr
        ), 6));
    }

    void resetLevel() {
        PlayLayer::resetLevel();

        auto face = m_fields->face;
        auto speech = m_fields->speech;
        if (!face || !speech) return;

        auto size = CCDirector::sharedDirector()->getWinSize();
        m_fields->angry = false;

        face->stopAllActions();
        face->setPosition({ size.width - 10.f, 8.f });
        face->setString("=^.^=");
        face->setColor({ 255, 255, 255 });
        face->setScale(0.6f);

        auto text = fmt::format("Deaths: {}. I'm counting.", m_fields->deaths);
        speech->setString(m_fields->deaths ? text.c_str() : "Don't disappoint me.");
    }
};
