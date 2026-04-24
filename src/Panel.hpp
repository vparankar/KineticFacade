#pragma once
#include "Environment.hpp"

class Panel {
public:
    int id;
    int x;
    int y;
    float currentState; // 0.0 (fully closed) to 1.0 (fully open)
    float targetState;

    Panel(int id, int x, int y);

    // Decision tree logic to determine target state based on environment
    float determineTargetState(const Environment& env);

    // Moves the panel slightly towards the target state
    // Returns true if state changed, false if already at target
    bool updateState(float stepSize = 0.05f);
};
