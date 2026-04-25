#pragma once
#include <vector>
#include "Panel.hpp"
#include "Scheduler.hpp"
#include "Environment.hpp"

class FacadeGrid {
private:
    int width;
    int height;
    std::vector<Panel> panels;
    Scheduler scheduler;

public:
    FacadeGrid(int w, int h);
    
    void updateEnvironment(const Environment& env);
    void tick();
    void render() const;
};
