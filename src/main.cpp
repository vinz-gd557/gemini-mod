#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "DraggableButton.hpp"
#include "MyMenu.cpp"

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        // Create the draggable button (Floating Button)
        auto sprite = CircleButtonSprite::createWithSpriteFrameName("geode.loader/geode-logo.png");
        sprite->setScale(0.8f);
        
        auto btn = DraggableButton::create(sprite, menu_selector(MyMenuLayer::onOpenMyMenu));
        
        auto menu = CCMenu::create();
        menu->addChild(btn);
        menu->setPosition({60, 60});
        this->addChild(menu, 1000); // Always on top

        return true;
    }

    void onOpenMyMenu(CCObject*) {
        MyModMenu::create()->show();
    }
};
