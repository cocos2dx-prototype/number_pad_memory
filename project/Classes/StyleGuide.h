//
//  StyleGuide.h
//  NumberPadMemory-desktop
//
//  Created by hoangbui-fe on 26/6/26.
//

#ifndef StyleGuide_h
#define StyleGuide_h

#include "cocos2d.h"

static const float PADDING_LEFT = 220.0f;
static const float PADDING_TOP  = 180.0f;
static const float NUMERIC_MARGIN_X = 20.0f;
static const float NUMERIC_WIDTH  = 160.0f;
static const float NUMERIC_HEIGHT = 120.0f;
static const float NUMERIC_MARGIN_Y = 10.0f;
static const float LABEL_NUMBER_FONT_SIZE = 50.0f;

static const cocos2d::Color4F NORMAL_STATE    = cocos2d::Color4F(cocos2d::Color4B(34, 35, 39 , 255));   // GRAY
static const cocos2d::Color4F PLAYBACK_STATE  = cocos2d::Color4F(cocos2d::Color4B(251, 231, 76 , 255)); // YELLOW
static const cocos2d::Color4F PLAYINPUT_STATE = cocos2d::Color4F(cocos2d::Color4B(81, 207, 61 , 255));  // GREEN

#endif /* StyleGuide_h */
