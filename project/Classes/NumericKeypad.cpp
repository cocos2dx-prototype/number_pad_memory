//
//  NumericKeypad.cpp
//  NumberPadMemory
//
//  Created by hoangbui-fe on 26/6/26.
//
//

#include "NumericKeypad.hpp"
#include "StyleGuide.h"
USING_NS_CC;

NumericKeypad::NumericKeypad() {

}

NumericKeypad::~NumericKeypad() {

}

NumericKeypad* NumericKeypad::createNumericKeypad() {
	auto pRet = new NumericKeypad();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	} else {
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool NumericKeypad::init() {
	if (!Node::init()) {
		return false;
	}

	{
		this->initValues();
		this->initObjects();
	}
    
	return true;
}

void NumericKeypad::update(float delta) {
	Node::update(delta);
}

void NumericKeypad::onEnter() {
	Node::onEnter();
    enableTouch();
}

void NumericKeypad::onExit() {
    _eventDispatcher->removeEventListener(_pTouchListener);
	Node::onExit();
}

void NumericKeypad::enableTouch() {
    auto listener = EventListenerTouchOneByOne::create();
    listener->onTouchBegan = CC_CALLBACK_2(NumericKeypad::onTouchBegan, this);
    
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
    
    _pTouchListener = listener;
}

bool NumericKeypad::onTouchBegan(Touch *touch, Event *unused_event) {
    if (!_touchEnable) {
        return false;
    }
    
    auto touchPos = touch->getLocation();
    Vec2 local = this->convertToNodeSpace(touchPos);
    Rect rect(0, 0, this->getContentSize().width, this->getContentSize().height);
    if (rect.containsPoint(local)) {
        showPlayerInputMode();
        if (_callback) {
            _callback(_number);
        }
        
        return true;
    }
    
    return false;
}

#pragma mark - ### Private Methods ###
void NumericKeypad::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;
}

void NumericKeypad::initObjects() {
	// DrawNode
    {
        auto drawNode = DrawNode::create();
        this->addChild(drawNode, kChildTagDrawNode);
        _drawNode = drawNode;
        this->setContentSize(Size(NUMERIC_WIDTH, NUMERIC_HEIGHT));
    }
    
    // Label Number
    {
        auto pLabel = Label::createWithTTF("0", "fonts/arial.ttf", LABEL_NUMBER_FONT_SIZE);
        this->addChild(pLabel, kChildTagLblNumber);
        pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        pLabel->setHorizontalAlignment(TextHAlignment::CENTER);
        pLabel->setPosition(Vec2(this->getContentSize() * 0.5f));
        pLabel->setColor(Color3B::WHITE);
        pLabel->enableBold();
        _pLblNumber = pLabel;
    }
    
    this->setCascadeOpacityEnabled(true);
}

void NumericKeypad::_drawRectByColor(DrawNode* drawNode, Color4F color) {
    drawNode->clear();
    const float w = NUMERIC_WIDTH;
    const float h = NUMERIC_HEIGHT;
    const float borderWidth = 4.0f;

    Vec2 bl(0, 0);
    Vec2 br(w, 0);
    Vec2 tr(w, h);
    Vec2 tl(0, h);

    // Fill color
    Color4F fillColor = color;

    // Border color
    Color4F borderColor = Color4F::WHITE;
    
    // Fill
    drawNode->drawSolidRect(bl, tr, fillColor);

    // Border
    drawNode->drawSegment(bl, br, borderWidth * 0.5f, borderColor);
    drawNode->drawSegment(br, tr, borderWidth * 0.5f, borderColor);
    drawNode->drawSegment(tr, tl, borderWidth * 0.5f, borderColor);
    drawNode->drawSegment(tl, bl, borderWidth * 0.5f, borderColor);
}

#pragma mark - ### Public Methods ###
void NumericKeypad::setNumber(int number) {
    _number = number;
    if (_pLblNumber != nullptr) {
        _pLblNumber->setString(std::to_string(number));
    }
}

void NumericKeypad::registerCB(std::function<void (int)> callback) {
    _callback = callback;
}

void NumericKeypad::showNormalMode() {
    _touchEnable = true;
    _drawRectByColor(_drawNode, NORMAL_STATE);
    _pLblNumber->setColor(Color3B::WHITE);
}

void NumericKeypad::showPlayBackMode() {
    _drawRectByColor(_drawNode, PLAYBACK_STATE);
    _pLblNumber->setColor(Color3B::BLACK);
    this->stopAllActions();
    this->setOpacity(0);
    Vector<FiniteTimeAction*> listActions;
    listActions.pushBack(FadeTo::create(0.15f, 255));
    listActions.pushBack(DelayTime::create(0.5f));
    listActions.pushBack(FadeTo::create(0.15f, 0));
    listActions.pushBack(CallFunc::create([this](){
        _drawRectByColor(_drawNode, NORMAL_STATE);
        _pLblNumber->setColor(Color3B::WHITE);
        this->setOpacity(255);
    }));
    this->runAction(Sequence::create(listActions));
}

void NumericKeypad::showPlayerInputMode() {
    _touchEnable = false;
    _drawRectByColor(_drawNode, PLAYINPUT_STATE);
    _pLblNumber->setColor(Color3B::BLACK);
    this->stopAllActions();
    this->setOpacity(0);
    Vector<FiniteTimeAction*> listActions;
    listActions.pushBack(FadeTo::create(0.15f, 255));
    this->runAction(Sequence::create(listActions));
}

