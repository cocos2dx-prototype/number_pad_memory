//
//  NumericKeypad.hpp
//  NumberPadMemory
//
//  Created by hoangbui-fe on 26/6/26.
//
//

#ifndef NumericKeypad_hpp
#define NumericKeypad_hpp

#include "cocos2d.h"

class NumericKeypad : public cocos2d::Node {
public:
	NumericKeypad();
	~NumericKeypad();

public:
	enum ChildTag {
        None = 0,
        kChildTagDrawNode,
        kChildTagLblNumber,
	};

public:
	static NumericKeypad* createNumericKeypad();

private:
	virtual bool init();
	virtual void update(float delta);
	virtual void onEnter();
	virtual void onExit();
    
    void enableTouch();
    bool onTouchBegan(cocos2d::Touch *touch, cocos2d::Event *unused_event);

#pragma mark - ### Class Attributes ###
private:
	cocos2d::Size _winSize;
	cocos2d::Vec2 _center;
    
    cocos2d::DrawNode* _drawNode = nullptr;
    cocos2d::Label* _pLblNumber = nullptr;
    
    cocos2d::EventListenerTouchOneByOne* _pTouchListener = nullptr;
    std::function<void (int)> _callback;
    int _number = 0;
    bool _touchEnable = false;

public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();
    void _drawRectByColor(cocos2d::DrawNode* drawNode, cocos2d::Color4F color);

public:
    void setNumber(int number);
    void setTouchEnable(bool enable);
    void registerCB(std::function<void (int)> callback);
    void showNormalMode();
    void showPlayBackMode();
    void showPlayerInputMode();
};

#endif /* NumericKeypad_hpp */
