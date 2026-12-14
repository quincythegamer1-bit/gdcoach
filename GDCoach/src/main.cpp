#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <array>
#include "ui.hpp"

using namespace geode::prelude;

class CoachPopup : public Popup {
protected:
    int m_pick = 0;
    CCSprite* m_face = nullptr;
    CCLabelBMFont* m_intro = nullptr;
    CCLayerColor* m_frame = nullptr;
    std::array<CCPoint, COACH_COUNT> m_spots;

    bool init() override {
        if (!Popup::init(300.f, 310.f, "GJ_square05.png")) return false;
        this->setTitle("Choose Your Coach");
        m_pick = chosenCoach();

        m_face = face(m_pick);
        fit(m_face, 46.f);
        m_face->setPosition({38.f, 250.f});
        m_mainLayer->addChild(m_face);
        m_intro = addBubble(m_mainLayer, {70.f, 250.f}, 214.f, 46.f, COACHES[m_pick].intro);

        m_frame = CCLayerColor::create(ccc4(110, 220, 60, 255), 50.f, 50.f);
        m_mainLayer->addChild(m_frame);

        for (int i = 0; i < COACH_COUNT; i++) {
            m_spots[i] = {51.f + (i % 4) * 66.f, 196.f - (i / 4) * 62.f};
            auto spr = face(i);
            fit(spr, 44.f);
            auto btn = CCMenuItemExt::createSpriteExtra(spr, [this, i](CCMenuItemSpriteExtra*) { this->select(i); });
            btn->setPosition(m_spots[i]);
            m_buttonMenu->addChild(btn);

            auto name = CCLabelBMFont::create(COACHES[i].name, "bigFont.fnt");
            name->limitLabelWidth(60.f, .35f, .1f);
            name->setPosition({m_spots[i].x, m_spots[i].y - 30.f});
            m_mainLayer->addChild(name);
        }

        auto ok = CCMenuItemExt::createSpriteExtra(ButtonSprite::create("Choose Coach"), [this](CCMenuItemSpriteExtra*) {
            Mod::get()->setSavedValue<int>("coach", m_pick);
            this->onClose(nullptr);
        });
        ok->setPosition({150.f, 22.f});
        m_buttonMenu->addChild(ok);
        this->select(m_pick);
        return true;
    }

    void select(int i) {
        m_pick = i;
        m_frame->setPosition({m_spots[i].x - 25.f, m_spots[i].y - 25.f});
        // Swap the texture of the large portrait.
        auto other = face(i);
        m_face->setTexture(other->getTexture());
        m_face->setTextureRect(other->getTextureRect());
        fit(m_face, 46.f);
        m_intro->setString(COACHES[i].intro);
    }

public:
    static CoachPopup* create() {
        auto ret = new CoachPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(CoachMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        auto menu = this->getChildByID("bottom-menu");
        if (!menu) return true;
        auto icon = face(chosenCoach());
        fit(icon, 45.f);
        auto button = CCMenuItemSpriteExtra::create(icon, this, menu_selector(CoachMenuLayer::onCoach));
        button->setID("coach-button"_spr);
        menu->addChild(button);
        menu->updateLayout();
        return true;
    }

    void onCoach(CCObject*) {
        CoachPopup::create()->show();
    }
};

class $modify(CoachPlayLayer, PlayLayer) {
    struct Fields {
        Ref<CCNode> bubble;
        int attempts = 0;
        int deaths = 0;
        int early = 0;
        int late = 0;
        int best = 0;      // best normal mode percent so far
        int sinceTalk = 0;
        bool dead = false;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        m_fields->best = level->m_normalPercent.value();
        this->coachSay(COACHES[chosenCoach()].start);
        return true;
    }

    void coachSay(std::string const& text) {
        if (!m_uiLayer) return;
        if (m_fields->bubble) m_fields->bubble->removeFromParent();

        auto node = CCNode::create();
        auto size = CCDirector::get()->getWinSize();
        auto spr = face(chosenCoach());
        fit(spr, 40.f);
        spr->setPosition({28.f, size.height - 52.f});
        node->addChild(spr);
        addBubble(node, {52.f, size.height - 52.f}, 170.f, 40.f, text);
        m_uiLayer->addChild(node, 100);
        m_fields->bubble = node;
        node->runAction(CCSequence::create(CCDelayTime::create(2.5f), CCHide::create(), nullptr));
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        bool anticheat = object == m_anticheatSpike;
        PlayLayer::destroyPlayer(player, object);
        // Only count real deaths, once per attempt (noclip and dual mode safe).
        if (anticheat || m_fields->dead || !player->m_isDead) return;
        m_fields->dead = true;

        auto const& coach = COACHES[chosenCoach()];
        auto f = m_fields.self();
        f->deaths++;

        if (m_level->isPlatformer()) {
            if (f->deaths % 3 == 1) this->coachSay(coach.mid[f->deaths % 3]);
            return;
        }

        int percent = this->getCurrentPercentInt();
        if (percent < 30) f->early++;
        if (percent >= 80) f->late++;

        if (!m_isPracticeMode && !m_isTestMode && percent > f->best) {
            f->best = percent;
            f->sinceTalk = 0;
            this->coachSay(fmt::format("{} ({}%)", coach.best, percent));
            return;
        }
        // Talk on late deaths, otherwise only every third death so it isn't spammy.
        if (percent < 80 && ++f->sinceTalk < 3) return;
        f->sinceTalk = 0;
        auto const& lines = percent < 30 ? coach.early : percent < 80 ? coach.mid : coach.late;
        this->coachSay(lines[f->deaths % 3]);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        m_fields->dead = false;
        m_fields->attempts++;
    }

    void levelComplete() {
        PlayLayer::levelComplete();
        auto const& coach = COACHES[chosenCoach()];
        this->coachSay(m_isPracticeMode ? "Practice clear! Now do it for real." : coach.win);
    }

    std::string review() {
        auto f = m_fields.self();
        std::string advice = "Keep playing and I'll learn your habits.";
        if (f->deaths >= 3) {
            if (f->early * 2 > f->deaths) advice = "Most deaths were early. Warm up and lock in from the start.";
            else if (f->late > 0) advice = "You're reaching the end. Practise the last part.";
            else advice = "Use practice mode on the part that keeps catching you.";
        }
        return fmt::format("Deaths: {}\nBest: {}%\n\n{}", f->deaths, f->best, advice);
    }
};

class $modify(CoachPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        auto play = PlayLayer::get();
        if (!play) return;
        auto icon = face(chosenCoach());
        fit(icon, 34.f);
        auto button = CCMenuItemSpriteExtra::create(icon, this, menu_selector(CoachPauseLayer::onReview));
        auto menu = CCMenu::create();
        menu->setPosition({CCDirector::get()->getWinSize().width - 30.f, 30.f});
        menu->addChild(button);
        this->addChild(menu, 10);
    }

    void onReview(CCObject*) {
        auto play = static_cast<CoachPlayLayer*>(PlayLayer::get());
        if (!play) return;
        auto text = play->review();
        FLAlertLayer::create(COACHES[chosenCoach()].name, text, "OK")->show();
    }
};
