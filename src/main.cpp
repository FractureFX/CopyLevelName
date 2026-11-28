#include <Geode/modify/LevelInfoLayer.hpp>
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