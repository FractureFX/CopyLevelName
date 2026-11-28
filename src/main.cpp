#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/ui/Notification.hpp>
#include <unordered_map>

using namespace geode::prelude;

std::string lvlname;

class $modify(MyLevelInfoLayer, LevelInfoLayer) {
	bool init(GJGameLevel* level, bool challenge) {
		if (!LevelInfoLayer::init(level, challenge)) return false;
		
		auto titlelabel = static_cast<CCLabelBMFont*>(
			this->getChildByID("title-label")
		);
		if (!titlelabel) {
			return true;
		}

		lvlname = titlelabel->getString();

		auto oldPos = titlelabel->getPosition();
		auto oldScale = titlelabel->getScale();

		auto newMenu = CCMenu::create();
		newMenu->setPosition({0,0});
		this->addChild(newMenu);
		
		auto newTitle = CCLabelBMFont::create(lvlname.c_str(), "bigFont.fnt");
		newTitle->setScale(oldScale);

		auto copyableText = CCMenuItemSpriteExtra::create(newTitle, this, menu_selector(MyLevelInfoLayer::onNewTitle));

		newMenu->addChild(copyableText);
		copyableText->setPosition(oldPos);

		titlelabel->setPosition(oldPos);
		titlelabel->setScale(oldScale);
		titlelabel->setVisible(false);

		return true;
	}

	void onNewTitle(CCObject* sender) {
		clipboard::write(lvlname);
		Notification::create("Copied to clipboard!", NotificationIcon::Success)->show();
	}
};

std::string lvlnamePause;

class $modify(MyPauseLayer, PauseLayer) {
	void customSetup() {
		PauseLayer::customSetup();

		auto mainLayer = this->getChildByID("main-layer");
		auto titlelabel = static_cast<CCLabelBMFont*>(
			mainLayer->getChildByID("level-name")
		);
		if (!titlelabel) {
			return;
		}
		
		auto playLayer = PlayLayer::get();
		auto lvl = playLayer->m_level;
		lvlnamePause = lvl->m_levelName;

		auto pos = titlelabel->getPosition();
		auto scale = titlelabel->getScale();

		auto titleMenu = CCMenu::create();
		titleMenu->setPosition({0,0});
		mainLayer->addChild(titleMenu);

		auto newTitle = CCLabelBMFont::create(lvlnamePause.c_str(), "bigFont.fnt");
		newTitle->setScale(scale);

		auto newClickTitle = CCMenuItemSpriteExtra::create(newTitle, this, menu_selector(MyPauseLayer::onPauseTitle));

		titleMenu->addChild(newClickTitle);
		newClickTitle->setPosition(pos);

		titlelabel->setPosition(pos);
		titlelabel->setScale(scale);	
		titlelabel->setVisible(false);
	}

	void onPauseTitle(CCObject* sender) {
		clipboard::write(lvlnamePause);
		Notification::create("Copied to clipboard!", NotificationIcon::Success)->show();
	}
};

std::unordered_map<LevelCell*, std::string> cellNames;

class $modify(MyLevelCell, LevelCell) {
    void loadFromLevel(GJGameLevel* level) {
		LevelCell::loadFromLevel(level);
        auto mainLayer = this->getChildByID("main-layer");
        auto oldTitle = static_cast<CCLabelBMFont*>(
            mainLayer->getChildByID("level-name")
        );
        if (!oldTitle) {
            return;
        }

    	cellNames[this] = oldTitle->getString();

        auto pos = oldTitle->getPosition();
        auto scale = oldTitle->getScale();

        auto titleMenu = CCMenu::create();
        titleMenu->setPosition({0,0});
        mainLayer->addChild(titleMenu);

        auto newTitle = CCLabelBMFont::create(cellNames[this].c_str(), "bigFont.fnt");
        newTitle->setScale(scale);

        auto newClickTitle = CCMenuItemSpriteExtra::create(newTitle, this, menu_selector(MyLevelCell::onCellTitleClick));

        titleMenu->addChild(newClickTitle);
        newClickTitle->setPosition(pos);
		newClickTitle->setAnchorPoint({0,0.5});

        oldTitle->setPosition(pos);
        oldTitle->setScale(scale);    
        oldTitle->setVisible(false);
    }

	void onCellTitleClick(CCObject* sender) {
		clipboard::write(cellNames[this]);
		Notification::create("Copied to clipboard!", NotificationIcon::Success)->show();
	}
};