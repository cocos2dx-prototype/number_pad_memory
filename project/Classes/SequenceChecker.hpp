//
//  SequenceChecker.hpp
//  NumberPadMemory-desktop
//
//  Created by hoangbui-fe on 26/6/26.
//

#ifndef SequenceChecker_hpp
#define SequenceChecker_hpp

#include <vector>

class SequenceChecker
{
public:
    enum class CheckResult
    {
        Correct,    // Current step completed, continue to next step
        Finished,   // All 8 steps completed
        Wrong       // Wrong input
    };

    SequenceChecker();

    // Generate a new random sequence and reset to step 1
    void reset();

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
};

#endif /* SequenceChecker_hpp */
