#include "FacadeGrid.hpp"
#include <iostream>
#include <cmath>

FacadeGrid::FacadeGrid(int w, int h) : width(w), height(h) {
    int idCounter = 0;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            panels.emplace_back(idCounter++, x, y);
        }
    }
}

void FacadeGrid::updateEnvironment(const Environment& env) {
    for (auto& panel : panels) {
        float newTarget = panel.determineTargetState(env);
        
        // If target differs significantly from current, schedule a transition
        if (std::abs(panel.currentState - newTarget) > 0.05f) {
            float priority = 1.0f;
            
            // Higher priority for wind safety
            if (env.windSpeed > 60.0f) {
                priority = 100.0f;
            } else if (std::abs(panel.currentState - newTarget) > 0.5f) {
                // Large moves get higher priority
                priority = 10.0f * std::abs(panel.currentState - newTarget);
            }
            
            scheduler.schedule(panel.id, newTarget, priority);
        }
    }
}

void FacadeGrid::tick() {
    // Process scheduled events (limit concurrent motors to 5)
    scheduler.processNext(panels, 5); 
    
    // Update active panels
    for (auto& panel : panels) {
        panel.updateState();
    }
}

void FacadeGrid::render() const {
    // Clear screen via ANSI (for terminals that support it)
    std::cout << "\033[2J\033[H";
    
    std::cout << "========= Kinetic Facade Simulation =========\n";
    std::cout << " Scheduler Queue Size: " << scheduler.queueSize() << "\n\n";
    
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const auto& panel = panels[y * width + x];
            
            // Determine visual representation based on current state
            // State: 0.0 (closed) to 1.0 (open)
            if (panel.currentState < 0.2f) {
                std::cout << "[-] "; // Closed
            } else if (panel.currentState < 0.5f) {
                std::cout << "[/] "; // A bit open
            } else if (panel.currentState < 0.8f) {
                std::cout << "[|] "; // Mostly open
            } else {
                std::cout << "[ ] "; // Fully open
            }
        }
        std::cout << "\n";
    }
}
