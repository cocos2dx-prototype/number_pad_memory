//
//  GameScene.cpp
//  NumberPadMemory
//
//  Created by hoangbui-fe on 26/6/26.
//
//

#include "GameScene.hpp"
#include "StyleGuide.h"

USING_NS_CC;

GameScene::GameScene() {

}

GameScene::~GameScene() {

}

Scene* GameScene::createGameScene() {
	auto pRet = new GameScene();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	} else {
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool GameScene::init() {
	if (!Scene::init()) {
		return false;
	}

	{
		this->initValues();
		this->initObjects();
	}

	return true;
}

void GameScene::update(float delta) {
	Scene::update(delta);
}

void GameScene::onEnter() {
	Scene::onEnter();

}

void GameScene::onExit() {
	Scene::onExit();
	
}

#pragma mark - ### Private Methods ###
void GameScene::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;
	_safeArea = Director::getInstance()->getSafeAreaRect();
}

void GameScene::initObjects() {
    {
        float posX = PADDING_LEFT;
        float posY = _winSize.height - PADDING_TOP;
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                int number = (r * 3 + c) + 1;
                auto pNumericKeypad = NumericKeypad::createNumericKeypad();
                this->addChild(pNumericKeypad, kChildTagNumericKeypad);
                pNumericKeypad->showNormalMode();
                pNumericKeypad->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
                pNumericKeypad->setPosition(Vec2(posX, posY));
                pNumericKeypad->setNumber(number);
                pNumericKeypad->registerCB([this](int number){
                    CCLOG("Pad Number is = %d", number);
                });
                
                _numericsNormalMode.pushBack(pNumericKeypad);
                
                std::pair<int, NumericKeypad*> pair = {number, pNumericKeypad};
                _mapNumericKeypadByNumber.insert(pair);
                
                posX += (NUMERIC_WIDTH + NUMERIC_MARGIN_X);
            }
            posX = PADDING_LEFT;
            posY -= (NUMERIC_HEIGHT + NUMERIC_MARGIN_Y);
        }
    }
}

#pragma mark - ### Public Methods ###

