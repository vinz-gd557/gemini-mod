#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include "DraggableButton.hpp"

using namespace geode::prelude;

class MyModMenu : public geode::Popup<> {
    CCLayer* m_tabLayer;
    int m_currentTab = 1;

protected:
    bool setup() override {
        this->setTitle("Mod Menu");
        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Sidebar Background
        auto bg = CCScale9Sprite::create("square02_001.png");
        bg->setContentSize({80, 220});
        bg->setPosition({45, winSize.height / 2 - 20});
        bg->setOpacity(100);
        this->m_mainLayer->addChild(bg);

        // Tab Buttons
        auto menu = CCMenu::create();
        menu->setPosition({45, winSize.height / 2 - 20});
        this->m_mainLayer->addChild(menu);

        auto createTab = [&](const char* name, int tag) {
            auto label = CCLabelBMFont::create(name, "goldFont.fnt");
            label->setScale(0.5f);
            auto btn = CCMenuItemSpriteExtra::create(label, this, menu_selector(MyModMenu::onTab));
            btn->setTag(tag);
            menu->addChild(btn);
        };

        createTab("Player", 1);
        createTab("Level", 2);
        createTab("Cosmetic", 3);
        createTab("Bot", 4);
        menu->alignItemsVerticallyWithPadding(15.f);

        m_tabLayer = CCLayer::create();
        this->m_mainLayer->addChild(m_tabLayer);
        
        showTab(1);
        return true;
    }

    void onTab(CCObject* sender) {
        showTab(sender->getTag());
    }

    void showTab(int tag) {
        m_tabLayer->removeAllChildren();
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto contentPos = CCPoint{210, 120};

        if (tag == 1) { // PLAYER TAB (FPS, TPS, HZ)
            auto label = CCLabelBMFont::create("Bypass Settings", "bigFont.fnt");
            label->setScale(0.5f);
            label->setPosition({contentPos.x, contentPos.y + 60});
            m_tabLayer->addChild(label);

            auto createBypassUI = [&](const char* name, float yOff) {
                auto txt = CCLabelBMFont::create(name, "chatFont.fnt");
                txt->setPosition({contentPos.x - 60, contentPos.y + yOff});
                m_tabLayer->addChild(txt);

                auto input = TextInput::create(80.f, "Value");
                input->setPosition({contentPos.x + 40, contentPos.y + yOff});
                input->setFilter("0123456789.");
                m_tabLayer->addChild(input);
            };

            createBypassUI("FPS:", 30);
            createBypassUI("TPS:", 0);
            createBypassUI("Hz:", -30);

        } else if (tag == 4) { // BOT REPLAY TAB
            auto label = CCLabelBMFont::create("Bot Replay (xdBot Style)", "bigFont.fnt");
            label->setScale(0.5f);
            label->setPosition({contentPos.x, contentPos.y + 60});
            m_tabLayer->addChild(label);

            auto status = CCLabelBMFont::create("Status: Idle", "chatFont.fnt");
            status->setPosition({contentPos.x, contentPos.y});
            m_tabLayer->addChild(status);

            auto btnMenu = CCMenu::create();
            btnMenu->setPosition({contentPos.x, contentPos.y - 40});
            m_tabLayer->addChild(btnMenu);

            auto recBtn = CCMenuItemSpriteExtra::create(CCLabelBMFont::create("Record", "goldFont.fnt"), this, nullptr);
            auto playBtn = CCMenuItemSpriteExtra::create(CCLabelBMFont::create("Play", "goldFont.fnt"), this, nullptr);
            btnMenu->addChild(recBtn);
            btnMenu->addChild(playBtn);
            btnMenu->alignItemsHorizontallyWithPadding(20.f);
        }
    }

public:
    static MyModMenu* create() {
        auto ret = new MyModMenu();
        if (ret && ret->init(380.f, 250.f)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};