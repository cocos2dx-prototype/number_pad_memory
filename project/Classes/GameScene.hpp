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

class GameScene : public cocos2d::Scene {
public:
	GameScene();
	~GameScene();

public:
	enum ChildTag {
        None = 0,
        kChildTagNumericKeypad,
	};

public:
	static cocos2d::Scene* createGameScene();

private:
	virtual bool init();
	virtual void update(float delta);
	virtual void onEnter();
	virtual void onExit();

#pragma mark - ### Class Attributes ###
private:
	cocos2d::Size _winSize;
	cocos2d::Vec2 _center;
	cocos2d::Rect _safeArea;
	float _scaleRatio;
    
    cocos2d::Vector<NumericKeypad*> _numericsNormalMode;
    std::map<int, NumericKeypad*> _mapNumericKeypadByNumber;

public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();

public:

};

#endif /* GameScene_hpp */
