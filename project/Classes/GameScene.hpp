//
//  GameScene.hpp
//  NumberPadMemory
//
//  Created by hoangbui-fe on 26/6/26.
//
//

#ifndef GameScene_hpp
#define GameScene_hpp

#include "cocos2d.h"
#include "NumericKeypad.hpp"
#include "GameDefine.h"
#include "SequenceChecker.hpp"

class GameScene : public cocos2d::Scene {
public:
	GameScene();
	~GameScene();

public:
	enum ChildTag {
        None = 0,
        kChildTagNumericKeypad,
        kChildTagLblScore,
        kChildTagLblTitle,
        kChildTagLblLength,
        kChildTagLblTips,
	};

public:
	static cocos2d::Scene* createGameScene();

private:
	virtual bool init();
	virtual void update(float delta);
	virtual void onEnter();
	virtual void onExit();
    
    void enableKeyboardEvent();
    void onKeyPressed(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event *event);
    void removeKeyboardEvent();

#pragma mark - ### Class Attributes ###
private:
	cocos2d::Size _winSize;
	cocos2d::Vec2 _center;
	cocos2d::Rect _safeArea;
	float _scaleRatio;
    
    cocos2d::LayerColor* _inputBlocker = nullptr;
    cocos2d::EventListenerKeyboard* _keyboardListener = nullptr;
    
    cocos2d::Vector<NumericKeypad*> _numericsNormalMode;
    std::map<int, NumericKeypad*> _mapNumericKeypadByNumber;
    
    cocos2d::Label* _pLblScore = nullptr;
    int _score = 0;
    
    cocos2d::Label* _pLblLength = nullptr;
    int _length = 2;
    
    cocos2d::Label* _pLblPlaybackMode = nullptr;
    
    cocos2d::Label* _pLblPlayerInputMode = nullptr;
    
    cocos2d::Label* _pLblGameOver = nullptr;
    cocos2d::Label* _pLblKeyboardTip = nullptr;
    
    SequenceChecker _sequenceChecker;
    GameState _state = GameState::Idle;
    std::vector<int> _playerInput;

public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();
    void _createInputBlocker();
    void _setInputBlocked(bool blocked);
    void _resetAllNumericKeypadToNormalState();
    void _hideAllTips();
    
    
    void _startGame();
    void _showCurrentSequence();
    void _onNumberPressed(int number);
    void _nextStep();
    void _failGame();
    void _gameWon();
    
    void _buildGameReset();
public:

};

#endif /* GameScene_hpp */
