//
//  GameDefine.h
//  NumberPadMemory-desktop
//
//  Created by hoangbui-fe on 26/6/26.
//

#ifndef GameDefine_h
#define GameDefine_h

enum class CheckResult
{
    Continue,      // Current input is correct, waiting for more numbers
    StepCompleted, // Current step completed
    Finished,      // Last step completed
    Wrong          // Wrong input
};

enum class GameState
{
    Idle,           // Waiting to start
    ShowSequence,   // Showing the sequence to the player
    WaitingInput,   // Player is entering the sequence
    StepSuccess,    // Correct input for this step
    StepFailed,     // Wrong input
    GameClear       // Finished all 8 steps
};

#endif /* GameDefine_h */
