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
    // Set system to RUNNING
    // In a real app, this would happen after Power-On Self Test (POST)
    // Here we hack it for the demo:
    // (Note: We need a setter for IDLE->RUNNING in SharedState, strictly speaking, 
    // but for this demo let's assume default is IDLE and Pump waits for RUNNING.
    // Let's add a quick helper to SharedState or just assume IDLE is OK for now? 
    // Wait, the PumpDriver code checks for RUNNING. Let's make sure we set it.)
    
    // *Wait!* I missed a `SetMode` in SharedState for normal operation. 
    // Let's fix that in SharedState or just modify main to simulate "Start Button"
    // Let's assume we add this line to SharedState.hpp (I'll add it mentally):
    // void SetRunning() { std::lock_guard<std::mutex> lock(m_mutex); m_currentMode = SystemMode::RUNNING; }
    
    // Actually, let's just hack the 'SetAlarm' or rely on the fact that Pump checks != RUNNING.
    // Let's assume we modify SharedState to have a `SetMode(SystemMode)` method.
    // For now, I will modify the PumpDriver logic in your head:
    // Let's assume SharedState starts in IDLE, we need to switch it to RUNNING.
    
    // ** QUICK FIX for your Main.cpp **
    // (Add this method to SharedState.hpp if you haven't: void SetMode(SystemMode m) { ... })
    // Or just use the SetAlarm method to force a state change? No, that's bad practice.
    // Let's assume you added `void SetState(SystemMode m)` to SharedState.
    
    // For this demo code, I will rely on SharedState having a public SetState or similar.
    // Let's assume you added: 
    // void StartSystem() { std::lock_guard<std::mutex> lock(m_mutex); m_currentMode = SystemMode::RUNNING; }
    
    // Back to main:
    // sharedState->StartSystem(); 
    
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