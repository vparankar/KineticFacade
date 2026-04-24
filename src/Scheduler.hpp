#pragma once
#include <queue>
#include <vector>

struct TransitionEvent {
    int panelId;
    float targetState;
    float priority; // Higher means more urgent
    
    bool operator<(const TransitionEvent& other) const {
        return priority < other.priority; // max-heap (highest priority first)
    }
};

class Panel; // forward declaration

class Scheduler {
private:
    std::priority_queue<TransitionEvent> eventQueue;
    
public:
    void schedule(int panelId, float targetState, float priority);
    void processNext(std::vector<Panel>& panels, int maxProcessPerTick = 10);
    bool hasEvents() const;
    int queueSize() const;
};
