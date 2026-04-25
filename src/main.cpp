#include "FacadeGrid.hpp"
#include "Environment.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    FacadeGrid facade(20, 10);
    
    Environment env = {
        20.0f, // windSpeed
        90.0f, // windDirection
        45.0f, // solarAngle
        22.0f  // temperature
    };
    
    int counter = 0;
    while (true) {
        // Change environment periodically
        if (counter % 30 == 0) {
            // Randomly fluctuate environment slightly
            env.windSpeed += (std::rand() % 21 - 10); // -10 to 10
            if (env.windSpeed < 0) env.windSpeed = 0;
            if (env.windSpeed > 100) env.windSpeed = 100;
            
            env.temperature += (std::rand() % 5 - 2); // -2 to 2
            
            env.solarAngle += (std::rand() % 11 - 5); // -5 to 5
            if (env.solarAngle < 0) env.solarAngle = 0;
            if (env.solarAngle > 90) env.solarAngle = 90;
            
            facade.updateEnvironment(env);
        }
        
        facade.tick();
        facade.render();
        
        std::cout << "\nEnvironment Sensors:\n"
                  << "Wind: " << env.windSpeed << " km/h\n"
                  << "Temp: " << env.temperature << " C\n"
                  << "Solar Elevation: " << env.solarAngle << " deg\n";
                  
        std::cout << "\nLegend:\n  [ ] Full Open\n  [|] Mostly Open\n  [/] Mostly Closed\n  [-] Closed (Max Shading/Wind Protection)\n";
        
        // Frame delay 100ms
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        counter++;
    }
    
    return 0;
}
