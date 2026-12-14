#pragma once
#include <Geode/Geode.hpp>
#include <algorithm>
#include <string>
#include "coaches.hpp"

inline int chosenCoach() {
    return std::clamp(geode::Mod::get()->getSavedValue<int>("coach", 0), 0, COACH_COUNT - 1);
}

inline cocos2d::CCSprite* face(int i) {
    auto name = fmt::format("{}/coach{}.png", geode::Mod::get()->getID(), i);
    auto spr = cocos2d::CCSprite::create(name.c_str());
    return spr ? spr : cocos2d::CCSprite::create();
}

inline void fit(cocos2d::CCNode* node, float width) {
    if (node->getContentSize().width > 0) node->setScale(width / node->getContentSize().width);
}

// White speech bubble with black text; returns the label so it can be changed.
inline cocos2d::CCLabelBMFont* addBubble(cocos2d::CCNode* parent, cocos2d::CCPoint pos, float w, float h, std::string const& text) {
    auto back = cocos2d::CCLayerColor::create(cocos2d::ccc4(255, 255, 255, 235), w, h);
    back->setPosition({pos.x, pos.y - h / 2});
    parent->addChild(back);
    auto label = cocos2d::CCLabelBMFont::create(text.c_str(), "chatFont.fnt", (w - 12.f) / .65f, cocos2d::kCCTextAlignmentCenter);
    label->setScale(.65f);
    label->setColor({20, 20, 20});
    label->setPosition({pos.x + w / 2, pos.y});
    parent->addChild(label);
    return label;
}
