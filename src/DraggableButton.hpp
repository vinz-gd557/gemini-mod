#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class DraggableButton : public CCMenuItemSprite {
    bool m_isDragging = false;
    CCPoint m_touchOffset;

public:
    static DraggableButton* create(CCNode* sprite, SEL_MenuHandler callback) {
        auto ret = new DraggableButton();
        if (ret && ret->initWithNormalSprite(sprite, sprite, nullptr, callback)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
        if (!CCMenuItemSprite::ccTouchBegan(touch, event)) return false;
        m_isDragging = false;
        m_touchOffset = this->getPosition() - this->getParent()->convertTouchToNodeSpace(touch);
        return true;
    }

    void ccTouchMoved(CCTouch* touch, CCEvent* event) override {
        CCMenuItemSprite::ccTouchMoved(touch, event);
        auto pos = this->getParent()->convertTouchToNodeSpace(touch) + m_touchOffset;
        this->setPosition(pos);
        m_isDragging = true;
    }

    void ccTouchEnded(CCTouch* touch, CCEvent* event) override {
        if (!m_isDragging) {
            CCMenuItemSprite::ccTouchEnded(touch, event);
        }
        m_isDragging = false;
    }
};