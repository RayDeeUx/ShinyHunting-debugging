#include "Geode/cocos/base_nodes/CCNode.h"
#include "Geode/cocos/cocoa/CCGeometry.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/cocos/particle_nodes/CCParticleSystemQuad.h"
#include "Geode/cocos/platform/win32/CCGL.h"
#include "Geode/cocos/sprite_nodes/CCSpriteFrameCache.h"
#include "Geode/platform/windows.hpp"
#include "Geode/ui/Label.hpp"
#include "Geode/utils/ColorCode.hpp"
#include "Geode/utils/SeedValue.hpp"
#include "ccTypes.h"
#include <Geode/Geode.hpp>
#include <Geode/binding/GameToolbox.hpp>
#include <gl/GL.h>
#include <wingdi.h>

using namespace geode::prelude;

auto shinyCompletions = Mod::get()->getSavedValue<std::unordered_set<int>>("shiny-completions");

#include <Geode/modify/LevelPage.hpp>
class $modify(HookedLevelPage, LevelPage) {
	void updateDynamicPage(GJGameLevel* level) {
		LevelPage::updateDynamicPage(level);
		
		log::info("{}", level->m_levelID);
		if (level != nullptr && shinyCompletions.contains(level->m_levelID)) {
			m_normalProgressBar->setColor({ 230, 194, 15 }); 
			m_normalProgressLabel->setFntFile("goldFont.fnt");
			m_normalProgressLabel->setScale(0.65);
		}
	}
};

#include <Geode/modify/LevelInfoLayer.hpp>
class $modify(HookedLevelInfoLayer, LevelInfoLayer) {
	bool init(GJGameLevel* level, bool challenge) {
		if (!LevelInfoLayer::init(level, challenge)) return false;

		if (shinyCompletions.contains(level->m_levelID)) {
			static_cast<CCSprite*>(getChildByID("normal-mode-bar")->getChildByIndex(0))->setColor({ 230, 194, 15 }); 
			auto normalPercentLabel = static_cast<CCLabelBMFont*>(getChildByID("normal-mode-percentage"));
			normalPercentLabel->setFntFile("goldFont.fnt");
			normalPercentLabel->setScale(0.5);
		}
		return true;
	}
};

#include <Geode/modify/PlayLayer.hpp>
class $modify(HookedPlayLayer, PlayLayer) {
	struct Fields {
		CCNode* m_shinyEffect = CCNode::create();
		Label* m_debugShinyLabel = Label::create("Hello!", "chatFont.fnt");
		float m_odds = 1.f;
		bool m_shinyAttempt = false;
	};
	
	bool init(GJGameLevel* level, bool dontCreateObjects) {
		if (!PlayLayer::init(level, dontCreateObjects)) return false;
		
		auto shinyTint = CCLayerColor::create();
		auto shinyParticles = GameToolbox::particleFromString("1000a-1a1a0.3a200a90a90a10a0a500a500a0a0a0a0a0a0a4a2a360a0a1a0a0.886275a0a0a0a1a0a1a1a0a0a0a0a0a0a0a0a1a0a0a0a0a0a0a0a0a0a0a0a0a2a1a0a0a0a4a0a0a0a0a0a0a0a0a0a0a0a0a0a0", CCParticleSystemQuad::create(), false);
		this->addChild(m_fields->m_shinyEffect);

		m_fields->m_shinyEffect->setID("shiny-effect"_spr);
		m_fields->m_shinyEffect->setVisible(false);
		m_fields->m_shinyEffect->setZOrder(1);

		m_fields->m_shinyEffect->addChild(shinyParticles);
		m_fields->m_shinyEffect->addChild(shinyTint);

		shinyTint->setColor({ 255, 255, 200 });
		shinyTint->setOpacity(255);
		shinyTint->setBlendFunc(ccBlendFunc(GL_DST_COLOR,GL_ONE_MINUS_SRC_ALPHA));
		m_fields->m_debugShinyLabel->setAnchorPoint({0.f, 0.f});
		m_fields->m_debugShinyLabel->setVisible(false);
		this->addChild(m_fields->m_debugShinyLabel);
		return true;
	}
	
	void resetLevel() {
		log::debug("resetting with %% of {}", getCurrentPercent());
		m_fields->m_odds = getCurrentPercent() >= 50 
			? m_fields->m_odds * (1.3 + (getCurrentPercent()-50) / 50 * 0.7)
			: 1.0;
		if (m_fields->m_odds > 1024.f) m_fields->m_odds = 1024.f;
		if (m_gameState.m_currentProgress >= 2400) {
			auto shinyPull = static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * 8192.f;
			m_fields->m_shinyAttempt = shinyPull < m_fields->m_odds;
			m_fields->m_debugShinyLabel->setText(fmt::format("Shiny: {}\n{}\n{} in 8192", m_fields->m_shinyAttempt, shinyPull, m_fields->m_odds));
			m_fields->m_shinyEffect->setVisible(m_fields->m_shinyAttempt);
		}
		PlayLayer::resetLevel();
	}

	void levelComplete() {
		PlayLayer::levelComplete();
		if (!m_fields->m_shinyAttempt) return;
		
		shinyCompletions.insert(m_level->m_levelID.value());
		Mod::get()->setSavedValue("shiny-completions", shinyCompletions);
	}

	void showCompleteText() {
		PlayLayer::showCompleteText();
		log::debug("Text!!!!!");

		if (!m_fields->m_shinyAttempt) return;

		for (CCObject* child : getChildrenExt()) {
			log::debug("balls 3D");
			CCSprite* levelCompleteSprite = typeinfo_cast<CCSprite*>(child);
			if (levelCompleteSprite != nullptr) {
				
				auto shinySprite = CCSprite::create("shiny_collected.png"_spr);
				levelCompleteSprite->setTexture(shinySprite->getTexture());
				levelCompleteSprite->setTextureRect(shinySprite->getTextureRect());

			}
		}
	}

	void updateColor(ccColor3B& color, float fadeTime, int colorID, bool blending, float opacity, ccHSVValue& copyHSV, int colorIDToCopy, bool copyOpacity, EffectGameObject* callerObject, int unk1, int unk2) {
		if (m_fields->m_shinyAttempt) {
			Color lol = Color(color);
			lol.applyH(180);
			auto lol2 = lol.to3B();
			PlayLayer::updateColor(lol2, fadeTime, colorID, blending, opacity, copyHSV, colorIDToCopy, copyOpacity, callerObject, unk1, unk2);
			return;
		}
		PlayLayer::updateColor(color, fadeTime, colorID, blending, opacity, copyHSV, colorIDToCopy, copyOpacity, callerObject, unk1, unk2);		
	}
};

#include <Geode/modify/PauseLayer.hpp>
class $modify(HookedPauseLayer, PauseLayer) {
	void customSetup() {
		PauseLayer::customSetup();
		Label* shinyOdds = Label::create(fmt::format("1 in {:.0f} Shiny Odds", 8192 / static_cast<HookedPlayLayer*>(PlayLayer::get())->m_fields->m_odds), "chatFont.fnt");
		shinyOdds->setAnchorPoint({0.f, 0.f});
		shinyOdds->setPosition(20, 0);
		shinyOdds->setScale(0.75);
		shinyOdds->setOpacity(64);
		shinyOdds->setOpacity(64);
		m_mainLayer->getChildByID("background")->addChild(shinyOdds);
	}
};

#include <Geode/modify/EndLevelLayer.hpp>
class $modify(HookedEndLevelLayer, EndLevelLayer) {
	void customSetup() {
		EndLevelLayer::customSetup();
		if (!static_cast<HookedPlayLayer*>(m_playLayer)->m_fields->m_shinyAttempt) return;

		static_cast<CCSprite*>(m_mainLayer->getChildByID("level-complete-text"))->initWithSpriteFrameName("shiny_collected.png"_spr);
		
		auto background = static_cast<CCSprite*>(m_mainLayer->getChildByID("background"));
		static_cast<CCSprite*>(background->getChildByID("left-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_side_001.png"_spr));
		static_cast<CCSprite*>(background->getChildByID("right-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_side_001.png"_spr));
		static_cast<CCSprite*>(background->getChildByID("top-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_top_001.png"_spr));
		static_cast<CCSprite*>(background->getChildByID("bottom-border"))->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("shiny_table_bottom_001.png"_spr));
	}
};