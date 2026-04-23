# Kinetic Facade Simulator

A C++ terminal-based simulation of a building facade consisting of a 2D grid of actuator panels. Each panel independently calculates an optimal configuration (openness) using a weighted decision tree fed by simulated environmental data (wind, solar angle, temperature). State transitions are coordinated and scheduled using a priority queue to mitigate conflicting actuations and avoid simulation "spikes."

This project heavily utilizes core Data Structures & Algorithms (DSA), specifically:
*   **2D Grids**: To geometrically represent and address facade panels.
*   **Weighted Decision Trees**: To evaluate competing environmental vectors (e.g. high wind requiring closing vs high solar requiring shading).
*   **Priority Queues (Max-Heaps)**: A scheduler handling asynchronous panel state changes, prioritizing high-urgency actuations.

## Building and Execution

### Prerequisites
You will need a standard C++ development environment:
*   **CMake** (version 3.10+)
*   A C++ compiler supporting **C++17** (GCC, Clang, or MSVC)

### Build Instructions

1.  Clone this repository to your local machine.
2.  Open a terminal and navigate to the root directory of the project.
3.  Create a build directory:
    ```bash
    mkdir build
    cd build
    ```
4.  Generate build files and compile using CMake:
    ```bash
    cmake ..
    cmake --build .
    ```

### Running the Simulator

After a successful build, execute the resulting binary from within the `build` directory:

*   **Linux / macOS:**
    ```bash
    ./KineticFacadeSimulator
    ```
*   **Windows (PowerShell/CMD):**
    ```cmd
    .\Debug\KineticFacadeSimulator.exe
    ```
    *(Note: Depending on your CMake generator, the executable might be placed directly in the `build/` directory instead).*

### Usage
Once started, the simulation will run entirely in the terminal, rendering the real-time panel grid states as ASCII art. Environmental changes happen automatically, and you can observe how the Priority Queue schedules and distributes the updates. Stop the simulation via `Ctrl+C`.
