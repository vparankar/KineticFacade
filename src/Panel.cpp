#include "Panel.hpp"
#include <cmath>
#include <algorithm>

Panel::Panel(int id, int x, int y) : id(id), x(x), y(y), currentState(1.0f), targetState(1.0f) {}

float Panel::determineTargetState(const Environment& env) {
    // Safety override: High wind closes the panels to protect them
    if (env.windSpeed > 80.0f) {
        return 0.0f; 
    }
    
    float newTarget = 1.0f; // Default open
    
    // Temperature and Solar Logic
    if (env.temperature > 25.0f) {
        // Hot outside, try to close to provide shade if sun is hitting
        if (env.solarAngle > 20.0f && env.solarAngle < 80.0f) {
            newTarget = 0.2f; // Mostly closed for shading
        } else {
            newTarget = 0.5f; // Half open
        }
    } else if (env.temperature < 15.0f) {
        // Cold outside, open to let natural sunlight heat the building
        if (env.solarAngle > 10.0f) {
            newTarget = 1.0f;
        } else {
            newTarget = 0.0f; // Close to retain heat if no sun
        }
    } else {
        // Mild temperature, pleasant, adapt to solar angle mainly for glare
        if (env.solarAngle > 30.0f && env.solarAngle < 60.0f) {
            newTarget = 0.6f;
        }
    }

    // Moderate wind logic
    if (env.windSpeed > 40.0f && env.windSpeed <= 80.0f) {
        // Prevent fully open to avoid wind damage
        newTarget = std::min(newTarget, 0.4f);
    }
    
    return newTarget;
}

bool Panel::updateState(float stepSize) {
    if (std::abs(currentState - targetState) < 0.01f) {
        currentState = targetState;
        return false;
    }
    
    if (currentState < targetState) {
        currentState = std::min(currentState + stepSize, targetState);
    } else {
        currentState = std::max(currentState - stepSize, targetState);
    }
    return true;
}
