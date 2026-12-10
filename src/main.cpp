#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelCell.hpp>

using namespace geode::prelude;

class $modify(MyLevelInfoLayer, LevelInfoLayer) {
	struct Fields {
		std::string lvlname;
	};
	bool init(GJGameLevel* level, bool challenge) {
		if (!LevelInfoLayer::init(level, challenge)) return false;
		
		auto titlelabel = static_cast<CCLabelBMFont*>(
			this->getChildByID("title-label")
		);
		if (!titlelabel) {
			return true;
		}

		m_fields->lvlname = level->m_levelName;

		auto oldPos = titlelabel->getPosition();
		auto oldScale = titlelabel->getScale();

		auto newMenu = CCMenu::create();
		newMenu->setPosition({0,0});
		this->addChild(newMenu);
		
		auto newTitle = CCLabelBMFont::create(m_fields->lvlname.c_str(), "bigFont.fnt");
		newTitle->setScale(oldScale);

		auto copyableText = CCMenuItemSpriteExtra::create(newTitle, this, menu_selector(MyLevelInfoLayer::onNewTitle));

		newMenu->addChild(copyableText);
		copyableText->setPosition(oldPos);

		titlelabel->setPosition(oldPos);
		titlelabel->setScale(oldScale);
		titlelabel->setVisible(false);

		return true;
	}

	void onNewTitle(CCObject*) {
		clipboard::write(m_fields->lvlname);
		Notification::create("Copied to clipboard!", NotificationIcon::Success)->show();
	}
};

class $modify(MyPauseLayer, PauseLayer) {
	struct Fields {
		std::string lvlnamePause;
	};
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
		m_fields->lvlnamePause = lvl->m_levelName;

		auto pos = titlelabel->getPosition();
		auto scale = titlelabel->getScale();

		auto titleMenu = CCMenu::create();
		titleMenu->setPosition({0,0});
		mainLayer->addChild(titleMenu);

		auto newTitle = CCLabelBMFont::create(m_fields->lvlnamePause.c_str(), "bigFont.fnt");
		newTitle->setScale(scale);

		auto newClickTitle = CCMenuItemSpriteExtra::create(newTitle, this, menu_selector(MyPauseLayer::onPauseTitle));

		titleMenu->addChild(newClickTitle);
		newClickTitle->setPosition(pos);

		titlelabel->setPosition(pos);
		titlelabel->setScale(scale);	
		titlelabel->setVisible(false);
	}

	void onPauseTitle(CCObject*) {
		clipboard::write(m_fields->lvlnamePause);
		Notification::create("Copied to clipboard!", NotificationIcon::Success)->show();
	}
};

class $modify(MyLevelCell, LevelCell) {
    struct Fields {
		std::string cellName;
	};
	void loadCustomLevelCell() {
		LevelCell::loadCustomLevelCell();
        auto mainLayer = this->getChildByID("main-layer");
        auto oldTitle = static_cast<CCLabelBMFont*>(
            mainLayer->getChildByID("level-name")
        );
        if (!oldTitle) {
            return;
        }

		auto level = this->m_level;
    	m_fields->cellName = level->m_levelName;

        auto pos = oldTitle->getPosition();
        auto scale = oldTitle->getScale();

        auto titleMenu = CCMenu::create();
        titleMenu->setPosition({0,0});
        mainLayer->addChild(titleMenu);

        auto newTitle = CCLabelBMFont::create(m_fields->cellName.c_str(), "bigFont.fnt");
        newTitle->setScale(scale);

        auto newClickTitle = CCMenuItemSpriteExtra::create(newTitle, this, menu_selector(MyLevelCell::onCellTitleClick));

        titleMenu->addChild(newClickTitle);
        newClickTitle->setPosition(pos);
		newClickTitle->setAnchorPoint({0,0.5});

        oldTitle->setPosition(pos);
        oldTitle->setScale(0.f);   
        oldTitle->setVisible(false);
    }

	void onCellTitleClick(CCObject*) {
		clipboard::write(m_fields->cellName);
		Notification::create("Copied to clipboard!", NotificationIcon::Success)->show();
	}
};