#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/ui/Notification.hpp>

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
		newMenu->setID("copy-title-menu");
		this->addChild(newMenu);
		
		auto newTitle = CCLabelBMFont::create(lvlname.c_str(), "bigFont.fnt");
		newTitle->setScale(oldScale);

		auto copyableText = CCMenuItemSpriteExtra::create(newTitle, this, menu_selector(MyLevelInfoLayer::onNewTitle));
		copyableText->setID("level-title-new");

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
		auto titlelabelPause = static_cast<CCLabelBMFont*>(
			mainLayer->getChildByID("level-name")
		);
		if (!titlelabelPause) {
			return;
		}
		
		auto playLayer = PlayLayer::get();
		auto lvl = playLayer->m_level;
		lvlnamePause = lvl->m_levelName;

		auto pos = titlelabelPause->getPosition();
		auto scale = titlelabelPause->getScale();

		auto titleMenuPause = CCMenu::create();
		titleMenuPause->setPosition({0,0});
		mainLayer->addChild(titleMenuPause);

		auto newPauseTitle = CCLabelBMFont::create(lvlnamePause.c_str(), "bigFont.fnt");
		newPauseTitle->setScale(scale);

		auto newClickTitle = CCMenuItemSpriteExtra::create(newPauseTitle, this, menu_selector(MyPauseLayer::onPauseTitle));
		newClickTitle->setID("new-click-title");

		titleMenuPause->addChild(newClickTitle);
		newClickTitle->setPosition(pos);

		titlelabelPause->setPosition(pos);
		titlelabelPause->setScale(scale);	
		titlelabelPause->setVisible(false);
	}

	void onPauseTitle(CCObject* sender) {
		clipboard::write(lvlnamePause);
		Notification::create("Copied to clipboard!", NotificationIcon::Success)->show();
	}
};
