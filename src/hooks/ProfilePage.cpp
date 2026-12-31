#include "Macros.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/ProfilePage.hpp>

using namespace geode::prelude;

class $modify(MyProfilePage, ProfilePage) {
    struct Fields {
        // make ship/jetpack toggle
        bool hasLoaded = false;
    };

    // NOTE: ProfilePage::toggleShip was removed in GD 2.2091, so the ship/jetpack
    // toggle hook is gone. The ship/jetpack icon shown while toggling on a profile
    // is now whatever GD itself sets.

    SimplePlayer* getPlayer(CCNode* node) {
        if (!node) return nullptr;
        return findFirstChildRecursive<SimplePlayer>(node, [](auto) { return true; });
    }

    // null-safe: an icon that is missing in the profile menu is simply skipped
    void applyIcon(CCNode* menu, char const* id, int frame, IconType type, ccColor3B c1, ccColor3B c2, ccColor3B glowColor, bool glow) {
        if (!menu) return;
        auto player = this->getPlayer(menu->getChildByID(id));
        if (!player) return;
        player->updatePlayerFrame(frame, type);
        player->setColor(c1);
        player->setSecondColor(c2);
        player->enableCustomGlowColor(glowColor);
        player->m_hasGlowOutline = glow;
        player->updateColors();
    }

    void on2PToggle(CCObject* sender) {
        auto GM = GameManager::get();
        auto toggler = typeinfo_cast<CCMenuItemToggler*>(sender);
        if (!toggler || !m_mainLayer) return;
        auto menu = m_mainLayer->getChildByID("player-menu");
        if (!menu) return;

        bool normal = toggler->isOn();
        SDI_SET_VALUE(bool, "2pselected", !normal);

        int glowidx;
        int color1, color2;
        bool glow;
        if (normal) {
            glowidx = GM->getPlayerGlowColor();
            color1 = GM->getPlayerColor();
            color2 = GM->getPlayerColor2();
            glow = GM->getPlayerGlow();
        } else {
            glowidx = SDI_GET_VALUE(int64_t, "colorglow", 0);
            color1 = SDI_GET_VALUE(int64_t, "color1", 0);
            color2 = SDI_GET_VALUE(int64_t, "color2", 0);
            glow = SDI_GET_VALUE(bool, "glow", false);
        }
        if (glowidx == -1) glowidx = 0;
        auto c1 = GM->colorForIdx(color1);
        auto c2 = GM->colorForIdx(color2);
        auto cg = GM->colorForIdx(glowidx);

        auto pick = [&](char const* key, int normalFrame) -> int {
            return normal ? normalFrame : (int)SDI_GET_VALUE(int64_t, key, 1);
        };

        this->applyIcon(menu, "player-icon", pick("cube", GM->getPlayerFrame()), IconType::Cube, c1, c2, cg, glow);

        // ship slot: either ship or jetpack depending on the button's tag
        if (auto shipNode = menu->getChildByID("player-ship")) {
            auto shipType = (IconType)shipNode->getTag();
            if (shipType == IconType::Jetpack) {
                this->applyIcon(menu, "player-ship", pick("jetpack", GM->getPlayerJetpack()), IconType::Jetpack, c1, c2, cg, glow);
            } else {
                this->applyIcon(menu, "player-ship", pick("ship", GM->getPlayerShip()), IconType::Ship, c1, c2, cg, glow);
            }
        }
        // separate jetpack button (if the profile has one)
        this->applyIcon(menu, "player-jetpack", pick("jetpack", GM->getPlayerJetpack()), IconType::Jetpack, c1, c2, cg, glow);

        this->applyIcon(menu, "player-ball", pick("roll", GM->getPlayerBall()), IconType::Ball, c1, c2, cg, glow);
        this->applyIcon(menu, "player-ufo", pick("bird", GM->getPlayerBird()), IconType::Ufo, c1, c2, cg, glow);
        this->applyIcon(menu, "player-wave", pick("dart", GM->getPlayerDart()), IconType::Wave, c1, c2, cg, glow);
        this->applyIcon(menu, "player-robot", pick("robot", GM->getPlayerRobot()), IconType::Robot, c1, c2, cg, glow);
        this->applyIcon(menu, "player-spider", pick("spider", GM->getPlayerSpider()), IconType::Spider, c1, c2, cg, glow);
        this->applyIcon(menu, "player-swing", pick("swing", GM->getPlayerSwing()), IconType::Swing, c1, c2, cg, glow);
    }

    // static ProfilePage* create(int p0, bool p1) {
    //     auto res = ProfilePage::create(p0, p1);
    //     log::error("ProfilePage:create");
    //     return res;
    // }

    // void setupCommentsBrowser(cocos2d::CCArray* p0) {
    //     ProfilePage::setupCommentsBrowser(p0);
    //     log::info("ProfilePage::setupCommentsBrowser");
    // }

    void loadPageFromUserInfo(GJUserScore* p0){
        ProfilePage::loadPageFromUserInfo(p0);

        SDI_SET_VALUE(bool, "2pselected", false);
        auto GM = GameManager::get();

        if (this->m_ownProfile) {
            if (auto menu = m_mainLayer->getChildByID("player-menu")) {
                int glowidx = GM->getPlayerGlowColor();
                if (glowidx == -1) glowidx = 0;

                if (auto player = getPlayer(menu->getChildByID("player-icon"))) {
                    player->updatePlayerFrame(GM->getPlayerFrame(), IconType::Cube);
                    player->setColor(GM->colorForIdx(GM->getPlayerColor()));
                    player->setSecondColor(GM->colorForIdx(GM->getPlayerColor2()));
                    player->enableCustomGlowColor(GM->colorForIdx(glowidx));
                    player->m_hasGlowOutline = GM->getPlayerGlow();
                    player->updateColors();
                }

                if (auto player = getPlayer(menu->getChildByID("player-ship"))) {
                    player->updatePlayerFrame(GM->getPlayerShip(), IconType::Ship);
                    player->setColor(GM->colorForIdx(GM->getPlayerColor()));
                    player->setSecondColor(GM->colorForIdx(GM->getPlayerColor2()));
                    player->enableCustomGlowColor(GM->colorForIdx(glowidx));
                    player->m_hasGlowOutline = GM->getPlayerGlow();
                    player->updateColors();
                }

                if (auto player = getPlayer(menu->getChildByID("player-ball"))) {
                    player->updatePlayerFrame(GM->getPlayerBall(), IconType::Ball);
                    player->setColor(GM->colorForIdx(GM->getPlayerColor()));
                    player->setSecondColor(GM->colorForIdx(GM->getPlayerColor2()));
                    player->enableCustomGlowColor(GM->colorForIdx(glowidx));
                    player->m_hasGlowOutline = GM->getPlayerGlow();
                    player->updateColors();
                }

                if (auto player = getPlayer(menu->getChildByID("player-ufo"))) {
                    player->updatePlayerFrame(GM->getPlayerBird(), IconType::Ufo);
                    player->setColor(GM->colorForIdx(GM->getPlayerColor()));
                    player->setSecondColor(GM->colorForIdx(GM->getPlayerColor2()));
                    player->enableCustomGlowColor(GM->colorForIdx(glowidx));
                    player->m_hasGlowOutline = GM->getPlayerGlow();
                    player->updateColors();
                }

                if (auto player = getPlayer(menu->getChildByID("player-wave"))) {
                    player->updatePlayerFrame(GM->getPlayerDart(), IconType::Wave);
                    player->setColor(GM->colorForIdx(GM->getPlayerColor()));
                    player->setSecondColor(GM->colorForIdx(GM->getPlayerColor2()));
                    player->enableCustomGlowColor(GM->colorForIdx(glowidx));
                    player->m_hasGlowOutline = GM->getPlayerGlow();
                    player->updateColors();
                }

                if (auto player = getPlayer(menu->getChildByID("player-robot"))) {
                    player->updatePlayerFrame(GM->getPlayerRobot(), IconType::Robot);
                    player->setColor(GM->colorForIdx(GM->getPlayerColor()));
                    player->setSecondColor(GM->colorForIdx(GM->getPlayerColor2()));
                    player->enableCustomGlowColor(GM->colorForIdx(glowidx));
                    player->m_hasGlowOutline = GM->getPlayerGlow();
                    player->updateColors();
                }

                if (auto player = getPlayer(menu->getChildByID("player-spider"))) {
                    player->updatePlayerFrame(GM->getPlayerSpider(), IconType::Spider);
                    player->setColor(GM->colorForIdx(GM->getPlayerColor()));
                    player->setSecondColor(GM->colorForIdx(GM->getPlayerColor2()));
                    player->enableCustomGlowColor(GM->colorForIdx(glowidx));
                    player->m_hasGlowOutline = GM->getPlayerGlow();
                    player->updateColors();
                }

                if (auto player = getPlayer(menu->getChildByID("player-swing"))) {
                    player->updatePlayerFrame(GM->getPlayerSwing(), IconType::Swing);
                    player->setColor(GM->colorForIdx(GM->getPlayerColor()));
                    player->setSecondColor(GM->colorForIdx(GM->getPlayerColor2()));
                    player->enableCustomGlowColor(GM->colorForIdx(glowidx));
                    player->m_hasGlowOutline = GM->getPlayerGlow();
                    player->updateColors();
                }
            }
        }

        if (this->m_ownProfile && !m_fields->hasLoaded) {
            m_fields->hasLoaded = true;

            if (auto menu = m_mainLayer->getChildByID("left-menu")) {
                menu->setContentHeight(menu->getContentHeight()*2);
                menu->setPositionY(menu->getPositionY() - menu->getContentHeight()/4);

                auto label = CCLabelBMFont::create("2P", "bigFont.fnt");
                auto sprite2POff = CircleButtonSprite::create(label, CircleBaseColor::Green, CircleBaseSize::Medium);
                sprite2POff->setScale(0.7f);
                auto sprite2POn = CircleButtonSprite::create(label, CircleBaseColor::Cyan, CircleBaseSize::Medium);
                sprite2POn->setScale(0.7f);

                auto toggler = CCMenuItemToggler::create(sprite2POff, sprite2POn, this, menu_selector(MyProfilePage::on2PToggle));
                toggler->setID("2p-toggler");
                menu->addChild(toggler);
                menu->updateLayout();
            }
        }
    }
};
