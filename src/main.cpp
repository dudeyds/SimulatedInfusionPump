#include "PumpDriver.hpp"
#include "SensorDriver.hpp"
#include "SafetyExecutive.hpp"
#include "SharedState.hpp"
#include <iostream>
#include <thread>
#include <chrono>

// Helper to log test steps
void LogStep(const std::string& msg) {
    std::cout << "\n[TEST SCENARIO] " << msg << " ========================================" << std::endl;
}

int main() {
    std::cout << "BOOTING IEC 62304 SIMULATION..." << std::endl;

    // 1. Initialize Memory (Deterministic / Stack based where possible)
    auto sharedState = std::make_unique<SharedState>();
    
    // 2. Dependency Injection
    PumpDriver pump(*sharedState);
    SensorDriver sensor(*sharedState);
    SafetyExecutive safety(*sharedState, sensor, pump);

    // 3. Start Threads
    LogStep("Phase 1: Normal Operation (2 Seconds)");
    
    pump.Start();
    sensor.Start();
    safety.Start();

    // KICKSTART THE SYSTEM
    sharedState->StartSystem();

    // Let it run normally
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // 4. Inject Fault: AIR IN LINE
    LogStep("Phase 2: INJECTING FAULT (Air Detected)");
    std::cout << ">> SIMULATING BUBBLE IN TUBE..." << std::endl;
    sharedState->SetAirDetected(true); // This simulates the ADC reading 5V (Air)

    // Wait for Safety Logic to react
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // 5. Verify Safe State
    LogStep("Phase 3: Verification");
    SystemMode currentMode = sharedState->GetMode();
    
    if (currentMode == SystemMode::ALARM_AIR_IN_LINE) {
        std::cout << "[PASS] System successfully entered SAFE STATE: ALARM_AIR_IN_LINE" << std::endl;
    } else {
        std::cerr << "[FAIL] System did NOT stop! Patient at risk." << std::endl;
    }

    LogStep("Shutting Down...");
    return 0;
}