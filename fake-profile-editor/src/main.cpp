#include <Geode/Geode.hpp>
#include <Geode/modify/ProfilePage.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

class $modify(MyProfilePage, ProfilePage) {
    // We use fields to keep track of our custom labels/inputs locally
    struct Fields {
        bool m_isEdited = false;
        CCLabelBMFont* m_warningLabel = nullptr;
    };

    void loadPageFromUserInfo(GJUserScore* score) {
        ProfilePage::loadPageFromUserInfo(score);

        // Only allow editing if it's our own profile
        if (!m_ownProfile) return;

        auto winSize = CCDirector::get()->getWinSize();
        auto mainLayer = m_mainLayer;

        // Add the Warning Disclaimer
        if (Mod::get()->getSettingValue<bool>("show-warning")) {
            auto warning = CCLabelBMFont::create("Using Fake Profile Editor!", "goldFont.fnt");
            warning->setScale(0.5f);
            warning->setPosition({ winSize.width / 2, winSize.height / 2 + 125 });
            warning->setOpacity(150);
            mainLayer->addChild(warning);
            m_fields->m_warningLabel = warning;
        }

        // Logic for making labels interactive
        // In a full implementation, you would loop through the children of m_mainLayer,
        // find the stat labels, and wrap them in a CCMenuItem with a text input popup.
        // For brevity, here is how you would trigger a simple input for the Username:
        
        auto nameLabel = static_cast<CCLabelBMFont*>(mainLayer->getChildByID("username-label"));
        if (nameLabel) {
            // This is a simplified example of making the name clickable
            auto menu = CCMenu::create();
            menu->setPosition(nameLabel->getPosition());
            nameLabel->setPosition({0, 0});
            
            auto btn = CCMenuItemSpriteExtra::create(
                nameLabel,
                this,
                menu_selector(MyProfilePage::onEditStat)
            );
            menu->addChild(btn);
            mainLayer->addChild(menu);
        }
    }

    void onEditStat(CCObject* sender) {
        geode::createQuickPopup(
            "Edit Stat",
            "Enter the <cl>Fake Value</c> you want to display:",
            "Cancel", "Set",
            [this](auto, bool btn2) {
                if (btn2) {
                    // Logic to update the label text goes here
                    // Note: This does not save to the server!
                    FLAlertLayer::create("Success", "Stat visually updated.", "OK")->show();
                }
            }
        );
    }
};