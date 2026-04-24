#include "Scheduler.hpp"
#include "Panel.hpp"

void Scheduler::schedule(int panelId, float targetState, float priority) {
    eventQueue.push({panelId, targetState, priority});
}

void Scheduler::processNext(std::vector<Panel>& panels, int maxProcessPerTick) {
    int processed = 0;
    while (!eventQueue.empty() && processed < maxProcessPerTick) {
        TransitionEvent event = eventQueue.top();
        eventQueue.pop();
        
        // Find panel. In a sequential grid, ID normally matches index.
        for (auto& panel : panels) {
            if (panel.id == event.panelId) {
                // Set target state based on event
                panel.targetState = event.targetState;
                break;
            }
        }
        processed++;
    }
}

bool Scheduler::hasEvents() const {
    return !eventQueue.empty();
}

int Scheduler::queueSize() const {
    return eventQueue.size();
}
