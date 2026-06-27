//
//  SequenceChecker.hpp
//  NumberPadMemory-desktop
//
//  Created by hoangbui-fe on 26/6/26.
//

#ifndef SequenceChecker_hpp
#define SequenceChecker_hpp

#include <vector>
#include "GameDefine.h"

class SequenceChecker
{
public:
    SequenceChecker();

    void reset();               // New game (new shuffle)
    void nextStep();       // Reset validation index only

    // Check player's input against current step
    CheckResult check(const std::vector<int>& input);

    // Current step (1 ~ 8)
    int getCurrentStep() const;

    // Returns the expected numbers for the current step
    std::vector<int> getCurrentStepSequence() const;

    // Returns the complete shuffled sequence
    const std::vector<int>& getSequence() const;

private:
    std::vector<int> _sequence;
    int _currentStep;
    int _currentIndex = 0;
};

#endif /* SequenceChecker_hpp */
