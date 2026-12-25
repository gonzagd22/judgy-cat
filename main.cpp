#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(CatPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* face = nullptr;
        CCLabelBMFont* speech = nullptr;
        bool angry = false;
        int deaths = 0;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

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

        if (Mod::get()->getSettingValue<bool>("jokes")) {
            auto delay = Mod::get()->getSettingValue<int64_t>("joke-delay");
            this->schedule(schedule_selector(CatPlayLayer::tellJoke), static_cast<float>(delay));
        }
        return true;
    }

    void tellJoke(float) {
        auto speech = m_fields->speech;
        if (!speech || m_fields->angry) return;

        char const* jokes[] = {
            "Why did the cube quit? Too many sharp remarks.",
            "I'd tell you a spike joke, but you'd fall for it.",
            "What's your favorite key? Mine is the one you break.",
            "Your practice mode called. It misses you.",
            "Why do cats love GD? Nine lives, unlimited attempts.",
            "The ship part is easy. Said no one ever.",
            "I'm not distracting you. Am I? Am I?"
        };
        speech->setString(jokes[rand() % std::size(jokes)]);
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
        char const* mood;
        char const* line;
        ccColor3B color;

        if (percent >= 90) {
            char const* lines[] = {
                "NO. WAY. You did NOT just do that.",
                "I can't even look at you right now.",
                "That was the end! THE END!",
                "I'm telling everyone about this.",
                "Congratulations. You played yourself."
            };
            mood = "O_O";
            line = lines[rand() % std::size(lines)];
            color = { 255, 40, 40 };
        }
        else if (percent >= 60) {
            char const* lines[] = {
                "I was starting to believe in you!",
                "So close. I'm knocking your cup over.",
                "My nine lives can't take this.",
                "You choked harder than me on a hairball.",
                "I blinked and you ruined it.",
                "Nerves? Pathetic."
            };
            mood = ">:C";
            line = lines[rand() % std::size(lines)];
            color = { 255, 70, 70 };
        }
        else if (percent >= 20) {
            char const* lines[] = {
                "Seriously? That part?",
                "I've seen hairballs with more skill.",
                "Wake me up when you get good.",
                "Is your keyboard even plugged in?",
                "My litter box has better gameplay.",
                "A dog could do better. A DOG."
            };
            mood = "-_-";
            line = lines[rand() % std::size(lines)];
            color = { 255, 140, 60 };
        }
        else {
            char const* lines[] = {
                "That was fast. Impressive, really.",
                "Did you even press the button?",
                "Feed me instead. You're done.",
                "The spike says thanks for visiting.",
                "Speedrunning failure, I see.",
                "Have you considered chess?"
            };
            mood = ">:3";
            line = lines[rand() % std::size(lines)];
            color = { 255, 140, 60 };
        }

        if (!Mod::get()->getSettingValue<bool>("insults")) line = "";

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

    void levelComplete() {
        PlayLayer::levelComplete();

        auto face = m_fields->face;
        auto speech = m_fields->speech;
        if (!face || !speech) return;

        // A very reluctant celebration
        char const* lines[] = {
            "Fine. That was... acceptable.",
            "You won? I wasn't even watching.",
            "Don't let it go to your head.",
            "Okay, I'm a little proud. A LITTLE.",
            "Finally. Now feed me."
        };
        m_fields->angry = true;
        face->setString("^w^");
        face->setColor({ 80, 255, 120 });
        face->setScale(0.9f);
        speech->setString(lines[rand() % std::size(lines)]);
        face->runAction(CCJumpBy::create(1.2f, { 0.f, 0.f }, 20.f, 3));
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

// The cat that shows up in the menus
static void addMenuCat(CCNode* parent, char const* text) {
    if (!Mod::get()->getSettingValue<bool>("menu-cat")) return;

    auto size = CCDirector::sharedDirector()->getWinSize();

    auto face = CCLabelBMFont::create("=^.^=", "bigFont.fnt");
    face->setAnchorPoint({ 1.f, 1.f });
    face->setPosition({ size.width - 10.f, size.height - 45.f });
    face->setScale(0.6f);
    parent->addChild(face, 1000);

    auto speech = CCLabelBMFont::create(text, "chatFont.fnt");
    speech->setAnchorPoint({ 1.f, 1.f });
    speech->setPosition({ size.width - 10.f, size.height - 68.f });
    speech->setScale(0.8f);
    parent->addChild(speech, 1000);
}

class $modify(CatMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        addMenuCat(this, "Oh. You again.");
        return true;
    }
};

class $modify(CatLevelSelectLayer, LevelSelectLayer) {
    bool init(int page) {
        if (!LevelSelectLayer::init(page)) return false;
        addMenuCat(this, "Pick one. Fail it.");
        return true;
    }
};

class $modify(CatLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;
        addMenuCat(this, "This one? Really? Good luck.");
        return true;
    }
};
