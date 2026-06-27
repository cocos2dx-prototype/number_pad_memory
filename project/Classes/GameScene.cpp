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
    _startGame();
}

void GameScene::onExit() {
	Scene::onExit();
	
}

void GameScene::enableKeyboardEvent() {
    auto keyboard = EventListenerKeyboard::create();
    keyboard->onKeyPressed = CC_CALLBACK_2(GameScene::onKeyPressed, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(keyboard,this);
    
    _keyboardListener = keyboard;
}

void GameScene::onKeyPressed(EventKeyboard::KeyCode keyCode, Event *event) {
    if (keyCode == EventKeyboard::KeyCode::KEY_R) {
        _buildGameReset();
        removeKeyboardEvent();
    }
}

void GameScene::removeKeyboardEvent() {
    _eventDispatcher->removeEventListener(_keyboardListener);
    _keyboardListener = nullptr;
}

#pragma mark - ### Private Methods ###
void GameScene::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;
	_safeArea = Director::getInstance()->getSafeAreaRect();
}

void GameScene::initObjects() {
    _createInputBlocker();
    
    // Numeric Keypad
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
                    _onNumberPressed(number);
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
    
    // Score
    {
        auto pLabel = Label::createWithTTF("Score: 0", "fonts/arial.ttf", 25.0f);
        this->addChild(pLabel, kChildTagLblScore);
        pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE_LEFT);
        pLabel->setHorizontalAlignment(TextHAlignment::LEFT);
        pLabel->setPosition(Vec2(20.0f, _winSize.height - 50.0f));
        pLabel->enableBold();
        _pLblScore = pLabel;
    }
    
    // Title
    {
        auto pLabel = Label::createWithTTF("Number Pad Memory", "fonts/arial.ttf", 45.0f);
        this->addChild(pLabel, kChildTagLblTitle);
        pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        pLabel->setHorizontalAlignment(TextHAlignment::CENTER);
        pLabel->setPosition(Vec2(_center.x, _winSize.height - 50.0f));
        pLabel->enableBold();
    }
    
    // Length
    {
        auto pLabel = Label::createWithTTF("Length: 2", "fonts/arial.ttf", 25.0f);
        this->addChild(pLabel, kChildTagLblLength);
        pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE_RIGHT);
        pLabel->setHorizontalAlignment(TextHAlignment::RIGHT);
        pLabel->setPosition(Vec2(_winSize.width - 20.0f, _winSize.height - 50.0f));
        pLabel->enableBold();
        _pLblLength = pLabel;
    }
    
    // Label State
    {
        // Label Play Mode
        {
            auto pLabel = Label::createWithTTF("Watch Carefully", "fonts/arial.ttf", 30.0f);
            this->addChild(pLabel, kChildTagLblTips);
            pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            pLabel->setPosition(Vec2(_center.x, _winSize.height - 110.0f));
            pLabel->enableBold();
            pLabel->setColor(Color3B::YELLOW);
            pLabel->setVisible(false);
            _pLblPlaybackMode = pLabel;
        }
        
        // Label Player Input
        {
            auto pLabel = Label::createWithTTF("Your Turn - Repeat the Sequence", "fonts/arial.ttf", 30.0f);
            this->addChild(pLabel, kChildTagLblTips);
            pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            pLabel->setPosition(Vec2(_center.x, _winSize.height - 110.0f));
            pLabel->enableBold();
            pLabel->setColor(Color3B::GREEN);
            pLabel->setVisible(false);
            _pLblPlayerInputMode = pLabel;
        }
        
        // Label Game Over
        {
            // Game Over
            {
                auto pLabel = Label::createWithTTF("Incorrect Sequence", "fonts/arial.ttf", 28.0f);
                this->addChild(pLabel, kChildTagLblTips);
                pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
                pLabel->setPosition(Vec2(_center.x, _winSize.height - 100.0f));
                pLabel->enableBold();
                pLabel->setColor(Color3B::RED);
                pLabel->setVisible(false);
                _pLblGameOver = pLabel;
            }
            
            // Keyboard Tip
            {
                auto pLabel = Label::createWithTTF("Press R to Restart", "fonts/arial.ttf", 22.0f);
                this->addChild(pLabel, kChildTagLblTips);
                pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
                pLabel->setPosition(Vec2(_center.x, _winSize.height - 140.0f));
                pLabel->enableBold();
                pLabel->setColor(Color3B::WHITE);
                pLabel->setVisible(false);
                _pLblKeyboardTip = pLabel;
            }
        }
    }
}

void GameScene::_createInputBlocker() {
    _inputBlocker = LayerColor::create(
        cocos2d::Color4B(0, 0, 0, 0)); // Fully transparent

    _inputBlocker->setContentSize(Director::getInstance()->getVisibleSize());

    auto listener = EventListenerTouchOneByOne::create();

    listener->setSwallowTouches(true);

    listener->onTouchBegan = [](Touch*, Event*) {
        return true;    // Swallow every touch
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, _inputBlocker);

    _inputBlocker->setVisible(false);

    // Put it on the highest z-order
    this->addChild(_inputBlocker, INT_MAX);
}

void GameScene::_setInputBlocked(bool blocked) {
    _inputBlocker->setVisible(blocked);

    if (blocked) {
        _inputBlocker->resume();
    } else {
        _inputBlocker->pause();
    }
}

void GameScene::_resetAllNumericKeypadToNormalState() {
    for (const auto& pair : _mapNumericKeypadByNumber) {
        NumericKeypad* numericKeypad = pair.second;
        if (numericKeypad) {
            numericKeypad->showNormalMode();
        }
    }
}

void GameScene::_hideAllTips() {
    _pLblPlaybackMode->setVisible(false);
    _pLblPlayerInputMode->setVisible(false);
    _pLblGameOver->setVisible(false);
    _pLblKeyboardTip->setVisible(false);
}

void GameScene::_startGame() {
    _sequenceChecker.reset();
    _playerInput.clear();

    _state = GameState::ShowSequence;

    _showCurrentSequence();
}

void GameScene::_showCurrentSequence() {
    _hideAllTips();
    _pLblPlaybackMode->setVisible(true);
    
    std::vector<int> sequence = _sequenceChecker.getCurrentStepSequence();
    
    Vector<FiniteTimeAction*> listActions;
    for (size_t i = 0; i < sequence.size(); i++) {
        auto numericKeypad = _mapNumericKeypadByNumber.at(sequence[i]);
        if (numericKeypad) {
            listActions.pushBack(CallFunc::create([numericKeypad](){
                numericKeypad->showPlayBackMode();
            }));
            listActions.pushBack(DelayTime::create(0.8f));
        }
    }
    
    listActions.pushBack(CallFunc::create([this](){
        _hideAllTips();
        _pLblPlayerInputMode->setVisible(true);
        
        _playerInput.clear();
        _state = GameState::WaitingInput;
        
        _setInputBlocked(false);
    }));
    
    this->stopAllActions();
    this->runAction(Sequence::create(listActions));
}
void GameScene::_onNumberPressed(int number) {
    if (_state != GameState::WaitingInput)
        return;
    
    _playerInput.push_back(number);
    
    switch (_sequenceChecker.check(_playerInput)) {
        case CheckResult::Continue: {
            _state = GameState::WaitingInput;
        }
            break;

        case CheckResult::StepCompleted:
            _nextStep();
            break;

        case CheckResult::Finished:
            _gameWon();
            break;

        case CheckResult::Wrong:
            _failGame();
            break;
    }
}

void GameScene::_nextStep() {
    _setInputBlocked(true);
    _state = GameState::StepSuccess;

    ++_score;
    _pLblScore->setString(StringUtils::format("Score: %d", _score));
    
    ++_length;
    _pLblLength->setString(StringUtils::format("Length: %d", _length));
    
    this->stopAllActions();
    Vector<FiniteTimeAction*> listActions;
    listActions.pushBack(DelayTime::create(0.75f));
    listActions.pushBack(CallFunc::create([this]() {
        _resetAllNumericKeypadToNormalState();
        _playerInput.clear();

        _sequenceChecker.nextStep();

        _state = GameState::ShowSequence;

        _showCurrentSequence();
    }));
    this->runAction(Sequence::create(listActions));
}

void GameScene::_failGame() {
    _state = GameState::StepFailed;
    
    _score = 0;
    _pLblScore->setString(StringUtils::format("Score: %d", _score));
    
    _hideAllTips();
    _pLblGameOver->setVisible(true);
    _pLblKeyboardTip->setVisible(true);
    
    enableKeyboardEvent();
    _setInputBlocked(true);
    this->stopAllActions();
    Vector<FiniteTimeAction*> listActions;
    listActions.pushBack(DelayTime::create(0.5f));
    listActions.pushBack(CallFunc::create([this]() {
        _resetAllNumericKeypadToNormalState();
    }));
    this->runAction(Sequence::create(listActions));
}

void GameScene::_gameWon() {
    _hideAllTips();
    _setInputBlocked(true);
    this->stopAllActions();
    Vector<FiniteTimeAction*> listActions;
    listActions.pushBack(DelayTime::create(0.5f));
    listActions.pushBack(CallFunc::create([this]() {
        _buildGameReset();
    }));
    this->runAction(Sequence::create(listActions));
}

void GameScene::_buildGameReset() {
    _length = 2;
    _pLblLength->setString(StringUtils::format("Length: %d", _length));
    _resetAllNumericKeypadToNormalState();
    _playerInput.clear();
    _sequenceChecker.reset();
    _state = GameState::ShowSequence;
    _showCurrentSequence();
}

#pragma mark - ### Public Methods ###

