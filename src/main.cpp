#include "Geode/cocos/base_nodes/CCNode.h"
#include "Geode/cocos/cocoa/CCGeometry.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/cocos/particle_nodes/CCParticleSystemQuad.h"
#include "Geode/cocos/platform/win32/CCGL.h"
#include "Geode/cocos/sprite_nodes/CCSpriteFrameCache.h"
#include "Geode/loader/SettingV3.hpp"
#include "Geode/modify/Modify.hpp"
#include "Geode/platform/windows.hpp"
#include "Geode/ui/Label.hpp"
#include "Geode/utils/ColorCode.hpp"
#include "Geode/utils/SeedValue.hpp"
#include "Geode/utils/cocos.hpp"
#include "ccTypes.h"
#include <Geode/Enums.hpp>
#include <Geode/Geode.hpp>
#include <Geode/binding/GameToolbox.hpp>
#include <gl/GL.h>
#include <wingdi.h>

using namespace geode::prelude;

auto shinyCompletions = Mod::get()->getSavedValue<std::unordered_set<int>>("shiny-completions");

const char* mainLevelNormals[] = {
	"diffIcon_00_btn_001.png",
	"diffIcon_01_btn_001.png",
	"diffIcon_02_btn_001.png",
	"diffIcon_03_btn_001.png",
	"diffIcon_04_btn_001.png",
	"diffIcon_05_btn_001.png",
	"diffIcon_06_btn_001.png",
	"diffIcon_07_btn_001.png",
	"diffIcon_08_btn_001.png",
	"diffIcon_09_btn_001.png",
	"diffIcon_10_btn_001.png",
	"diffIcon_auto_btn_001.png",
};
const char* levelInfoNormals[] = {
	"difficulty_00_btn_001.png",
	"difficulty_01_btn_001.png",
	"difficulty_02_btn_001.png",
	"difficulty_03_btn_001.png",
	"difficulty_04_btn_001.png",
	"difficulty_05_btn_001.png",
	"difficulty_06_btn2_001.png",
	"difficulty_07_btn2_001.png",
	"difficulty_08_btn2_001.png",
	"difficulty_09_btn2_001.png",
	"difficulty_10_btn2_001.png",
	"difficulty_auto_btn_001.png",
};
const char* levelSearchNormals[] = {
	"difficulty_00_btn_001.png",
	"difficulty_01_btn_001.png",
	"difficulty_02_btn_001.png",
	"difficulty_03_btn_001.png",
	"difficulty_04_btn_001.png",
	"difficulty_05_btn_001.png",
	"difficulty_06_btn_001.png",
	"difficulty_07_btn_001.png",
	"difficulty_08_btn_001.png",
	"difficulty_09_btn_001.png",
	"difficulty_10_btn_001.png",
	"difficulty_auto_btn_001.png",
};
const char* mainLevelShinies[] = {
	"shiny_NA_icon.png"_spr,
	"shiny_easy_icon.png"_spr,
	"shiny_normal_icon.png"_spr,
	"shiny_hard_icon.png"_spr,
	"shiny_harder_icon.png"_spr,
	"shiny_insane_icon.png"_spr,
	"shiny_hard_demon_icon.png"_spr,
	"shiny_easy_demon_icon.png"_spr,
	"shiny_medium_demon_icon.png"_spr,
	"shiny_insane_demon_icon.png"_spr,
	"shiny_extreme_demon_icon.png"_spr,
	"shiny_auto_icon.png"_spr,
};
const char* levelInfoShinies[] = {
	"shiny_NA.png"_spr,
	"shiny_easy.png"_spr,
	"shiny_normal.png"_spr,
	"shiny_hard.png"_spr,
	"shiny_harder.png"_spr,
	"shiny_insane.png"_spr,
	"shiny_hard_demon.png"_spr,
	"shiny_easy_demon.png"_spr,
	"shiny_medium_demon.png"_spr,
	"shiny_insane_demon.png"_spr,
	"shiny_extreme_demon.png"_spr,
	"shiny_auto.png"_spr,
};
const char* levelSearchShinies[] = {
	"shiny_NA.png"_spr,
	"shiny_easy.png"_spr,
	"shiny_normal.png"_spr,
	"shiny_hard.png"_spr,
	"shiny_harder.png"_spr,
	"shiny_insane.png"_spr,
	"shiny_hard_demon_short.png"_spr,
	"shiny_easy_demon_short.png"_spr,
	"shiny_medium_demon_short.png"_spr,
	"shiny_insane_demon_short.png"_spr,
	"shiny_extreme_demon_short.png"_spr,
	"shiny_auto.png"_spr,
};

#include <Geode/modify/LevelPage.hpp>
class $modify(HookedLevelPage, LevelPage) {
	void updateDynamicPage(GJGameLevel* level) {
		LevelPage::updateDynamicPage(level);
		
		log::info("{}", level->m_levelID);
		if (level == nullptr) return;
		if (shinyCompletions.contains(level->m_levelID)) {
			m_normalProgressBar->setColor({ 230, 194, 15 }); 
			m_normalProgressLabel->setFntFile("goldFont.fnt");
			m_normalProgressLabel->setScale(0.65);
			for (int i = 0; i < 12; i++) {
				if (isSpriteFrameName(m_difficultySprite, mainLevelNormals[i])) {
					m_difficultySprite->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName(mainLevelShinies[i]));
					break;
				}
			}
		}
		else {
			m_normalProgressBar->setColor({ 0, 255, 0 }); 
			m_normalProgressLabel->setFntFile("bigFont.fnt");
			m_normalProgressLabel->setScale(0.5);
		}
	}
};

#include <Geode/modify/LevelCell.hpp>
class $modify(HookedLevelCell, LevelCell) {
	void loadFromLevel(GJGameLevel* level) {
		LevelCell::loadFromLevel(level);

		if (shinyCompletions.contains(level->m_levelID)) {
			auto difficultySprite = static_cast<CCSprite*>(m_mainLayer->getChildByID("difficulty-container")->getChildByID("difficulty-sprite"));
			if (difficultySprite == nullptr) return;
			for (int i = 0; i < 12; i++) {
				if (isSpriteFrameName(difficultySprite, levelSearchNormals[i])) {
					difficultySprite->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName(levelSearchShinies[i]));
					break;
				}
			}
		}
	}
};

#include <Geode/modify/LevelInfoLayer.hpp>
class $modify(HookedLevelInfoLayer, LevelInfoLayer) {
	void shinyCheck(GJGameLevel* level) {
		
		if (shinyCompletions.contains(level->m_levelID)) {
			for (int i = 0; i < 12; i++) {
				if (m_difficultySprite != nullptr && isSpriteFrameName(m_difficultySprite, levelInfoNormals[i])) {
					m_difficultySprite->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName(levelInfoShinies[i]));
					break;
				}
			}
			auto normalModeBar = getChildByID("normal-mode-bar");
			if (normalModeBar != nullptr)
				static_cast<CCSprite*>(normalModeBar->getChildByIndex(0))->setColor({ 230, 194, 15 }); 
			auto normalPercentLabel = static_cast<CCLabelBMFont*>(getChildByID("normal-mode-percentage"));
			if (normalPercentLabel == nullptr) return;
			normalPercentLabel->setFntFile("goldFont.fnt");
			normalPercentLabel->setScale(0.5);
		}
	}

	bool init(GJGameLevel* level, bool challenge) {
		if (!LevelInfoLayer::init(level, challenge)) return false;

		if (level != nullptr) shinyCheck(level);
		
		return true;
	}

	void updateLabelValues() {
		LevelInfoLayer::updateLabelValues();

		if (m_level != nullptr) shinyCheck(m_level);
	}
};

#include <Geode/modify/PlayLayer.hpp>
class $modify(HookedPlayLayer, PlayLayer) {
	void checkLegalAttempt() {
		m_fields->m_legalAttempt = 
			!m_isPracticeMode 
			&& !m_isTestMode
			&& !m_ignoreDamage
			&& !m_isPlatformer // idk how this would work yet, sort of a weird case
			&& m_level->m_levelType != GJLevelType::Editor;
	}

	struct Fields {
		CCNode* m_shinyEffect = CCNode::create();
		Label* m_debugShinyLabel = Label::create("Hello!", "chatFont.fnt");
		float m_odds = 1.f;
		bool m_shinyAttempt = false;
		bool m_legalAttempt = false;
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

		shinyParticles->setVisible(!Mod::get()->getSettingValue<bool>("disable-particles"));
		shinyTint->setVisible(!Mod::get()->getSettingValue<bool>("disable-tint"));

		shinyTint->setColor({ 255, 255, 220 });
		shinyTint->setOpacity(255);
		shinyTint->setBlendFunc(ccBlendFunc(GL_DST_COLOR,GL_ONE_MINUS_SRC_ALPHA));
		m_fields->m_debugShinyLabel->setAnchorPoint({0.f, 0.f});
		m_fields->m_debugShinyLabel->setVisible(false); // DEBUG INFO
		this->addChild(m_fields->m_debugShinyLabel);
		return true;
	}
	
	void resetLevel() {
		log::debug("resetting with %% of {}", getCurrentPercent());
		
		checkLegalAttempt();
		
		m_fields->m_odds = getCurrentPercent() >= 50 && m_fields->m_legalAttempt
			? m_fields->m_odds * (1.3 + (getCurrentPercent()-50) / 50 * 0.7)
			: 1.0;
		if (m_fields->m_odds > 1024.f) m_fields->m_odds = 1024.f;
		
		auto shinyPull = m_gameState.m_currentProgress >= 2400 && m_fields->m_legalAttempt
			? static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * 8192.f
			: RAND_MAX;
		m_fields->m_shinyAttempt = shinyPull < m_fields->m_odds;
		m_fields->m_shinyAttempt = true; // DEBUG ALWAYS SHINY 
		m_fields->m_debugShinyLabel->setText(fmt::format("Shiny: {}\n{}\n{} in 8192", m_fields->m_shinyAttempt, shinyPull, m_fields->m_odds));
		m_fields->m_shinyEffect->setVisible(m_fields->m_shinyAttempt);

		PlayLayer::resetLevel();
	}

	void levelComplete() {

		PlayLayer::levelComplete();

		checkLegalAttempt();
		if (!m_fields->m_shinyAttempt || !m_fields->m_legalAttempt) return;
		
		shinyCompletions.insert(m_level->m_levelID.value());
		Mod::get()->setSavedValue("shiny-completions", shinyCompletions);
	}

	void showCompleteText() {
		PlayLayer::showCompleteText();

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

#include <Geode/modify/GJEffectManager.hpp>
class $modify(HookedGJEffectManager, GJEffectManager) {

	PulseEffectAction* runPulseEffect(int targetID, bool targetGroup, float fadeInDuration, float holdDuration, float fadeOutDuration, PulseEffectType effectType, ccColor3B targetColor, ccHSVValue targetHSV, int copyID, bool mainOnly, bool detailOnly, bool exclusive, bool legacyHSV, int uniqueID, int controlID) {
		if (static_cast<HookedPlayLayer*>(PlayLayer::get())->m_fields->m_shinyAttempt) {
			Color lol = Color(targetColor);
			lol.applyH(180);
			targetColor = lol;
		}
		PulseEffectAction* ret = GJEffectManager::runPulseEffect(targetID, targetGroup, fadeInDuration, holdDuration, fadeOutDuration, effectType, targetColor, targetHSV, copyID, mainOnly, detailOnly, exclusive, legacyHSV, uniqueID, controlID);
		
		return ret;
	}
};

#include <Geode/modify/PauseLayer.hpp>
class $modify(HookedPauseLayer, PauseLayer) {
	void customSetup() {
		PauseLayer::customSetup();
		auto playLayer = static_cast<HookedPlayLayer*>(PlayLayer::get());
		playLayer->checkLegalAttempt();

		if (!Mod::get()->getSavedValue<bool>("show-odds")) return;
		Label* shinyOdds = Label::create(playLayer->m_fields->m_legalAttempt 
			? fmt::format("1 in {:.0f} Shiny Odds", 8192 / playLayer->m_fields->m_odds)
			: "Shinies Disabled",
			"chatFont.fnt");
		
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