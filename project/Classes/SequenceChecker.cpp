//
//  SequenceChecker.cpp
//  NumberPadMemory-desktop
//
//  Created by hoangbui-fe on 26/6/26.
//

#include "SequenceChecker.hpp"

#include <algorithm>
#include <numeric>
#include <random>

SequenceChecker::SequenceChecker() {
    reset();
}

void SequenceChecker::reset() {
    _sequence.resize(9);

    // Fill with 1~9
    std::iota(_sequence.begin(), _sequence.end(), 1);

    // Shuffle
    static std::random_device rd;
    static std::mt19937 rng(rd());

    std::shuffle(_sequence.begin(), _sequence.end(), rng);

    _currentStep = 1;
    _currentIndex = 0;
}

void SequenceChecker::nextStep() {
    if (_currentStep < 8) {
        ++_currentStep;
    }

    _currentIndex = 0;
}

CheckResult SequenceChecker::check(const std::vector<int>& input) {
    // Validate only newly entered values.
    while (_currentIndex < static_cast<int>(input.size())) {
        if (input[_currentIndex] != _sequence[_currentIndex]) {
            return CheckResult::Wrong;
        }

        ++_currentIndex;
    }

    const int expectedCount = _currentStep + 1;

    if (_currentIndex < expectedCount) {
        // Need more input for this step.
        return CheckResult::Continue;
    }

    if (_currentStep == 8) {
        return CheckResult::Finished;
    }

    return CheckResult::StepCompleted;
}

int SequenceChecker::getCurrentStep() const {
    return _currentStep;
}

std::vector<int> SequenceChecker::getCurrentStepSequence() const {
    return std::vector<int>(
        _sequence.begin(),
        _sequence.begin() + (_currentStep + 1));
}

const std::vector<int>& SequenceChecker::getSequence() const {
    return _sequence;
}
