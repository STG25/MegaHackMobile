#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <algorithm>

using namespace geode::prelude;

static bool g_menuOpen = false;
static bool g_speedEnabled = false;
static bool g_noclipEnabled = false;
static float g_speed = 1.0f;

class MobileHackPanel : public CCLayerColor {
public:
    bool init() {
        if (!CCLayerColor::initWithColor({15, 15, 22, 245}))
            return false;

        auto win = CCDirector::sharedDirector()->getWinSize();

        this->setContentSize({win.width * 0.88f, win.height * 0.78f});
        this->setPosition({
            win.width * 0.06f,
            win.height * 0.11f
        });

        auto title = CCLabelBMFont::create(
            "MEGAHACK MOBILE",
            "bigFont.fnt"
        );
        title->setScale(0.55f);
        title->setPosition({
            this->getContentWidth() / 2,
            this->getContentHeight() - 28
        });
        this->addChild(title);

        auto subtitle = CCLabelBMFont::create(
            "ANDROID EDITION",
            "goldFont.fnt"
        );
        subtitle->setScale(0.35f);
        subtitle->setPosition({
            this->getContentWidth() / 2,
            this->getContentHeight() - 53
        });
        this->addChild(subtitle);

        this->addCategory("UNIVERSAL", 75);
        this->addCategory("LEVEL", 145);
        this->addCategory("CREATOR", 215);
        this->addCategory("COSMETIC", 285);

        this->setScale(0.85f);
        this->setOpacity(0);

        this->runAction(CCSpawn::create(
            CCFadeTo::create(0.18f, 245),
            CCEaseBackOut::create(
                CCScaleTo::create(0.22f, 1.0f)
            ),
            nullptr
        ));

        return true;
    }

    void addCategory(const char* name, float y) {
        auto label = CCLabelBMFont::create(name, "bigFont.fnt");
        label->setScale(0.38f);
        label->setAnchorPoint({0, 0.5f});
        label->setPosition({25, this->getContentHeight() - y});
        this->addChild(label);
    }

    static MobileHackPanel* create() {
        auto ret = new MobileHackPanel();

        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }

        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(MegaHackPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects))
            return false;

        auto win = CCDirector::sharedDirector()->getWinSize();

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});

        auto logo = CCSprite::create("mh_logo.png"_spr);

        if (logo) {
            logo->setScale(0.45f);

            auto button = CCMenuItemSpriteExtra::create(
                logo,
                this,
                menu_selector(MegaHackPlayLayer::onMegaHackButton)
            );

            button->setPosition({38, 38});
            menu->addChild(button);
            this->addChild(menu, 9999);
        }

        return true;
    }

    void onMegaHackButton(CCObject*) {
        auto scene = CCDirector::sharedDirector()->getRunningScene();
        if (!scene) return;

        auto existing = scene->getChildByTag(198765);

        if (existing) {
            existing->removeFromParentAndCleanup(true);
            g_menuOpen = false;
        }
        else {
            auto panel = MobileHackPanel::create();

            if (panel) {
                panel->setTag(198765);
                scene->addChild(panel, 10000);
                g_menuOpen = true;
            }
        }
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (g_noclipEnabled)
            return;

        PlayLayer::destroyPlayer(player, object);
    }

    void onExit() {
        g_speedEnabled = false;
        g_noclipEnabled = false;
        g_speed = 1.0f;

        CCDirector::sharedDirector()
            ->getScheduler()
            ->setTimeScale(1.0f);

        PlayLayer::onExit();
    }
};
