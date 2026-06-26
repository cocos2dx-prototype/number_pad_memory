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
}

SequenceChecker::CheckResult SequenceChecker::check(const std::vector<int>& input) {
    const size_t expectedSize = static_cast<size_t>(_currentStep + 1);

    if (input.size() != expectedSize) {
        return CheckResult::Wrong;
    }

    for (size_t i = 0; i < expectedSize; ++i)
    {
        if (input[i] != _sequence[i]) {
            return CheckResult::Wrong;
        }
    }

    // Last step completed
    if (_currentStep == 8) {
        return CheckResult::Finished;
    }

    ++_currentStep;

    return CheckResult::Correct;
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
