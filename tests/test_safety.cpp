#include <gtest/gtest.h>
#include "../include/SafetyExecutive.hpp"
#include "../include/SharedState.hpp"
#include "../include/SensorDriver.hpp"
#include "../include/PumpDriver.hpp"

// Test Fixture: Sets up the "Infusion Pump" before every test
class SafetyTest : public ::testing::Test {
protected:
    std::unique_ptr<SharedState> state;
    std::unique_ptr<PumpDriver> pump;
    std::unique_ptr<SensorDriver> sensor;
    std::unique_ptr<SafetyExecutive> safety;

    void SetUp() override {
        // Reset everything before each test
        state = std::make_unique<SharedState>();
        pump = std::make_unique<PumpDriver>(*state);
        sensor = std::make_unique<SensorDriver>(*state);
        safety = std::make_unique<SafetyExecutive>(*state, *sensor, *pump);
    }
};

// 1. Verify Traceability: RISK-01 / SRS-SAFE-001
TEST_F(SafetyTest, SensorDetectsAir_TriggersAlarm) {
    // Arrange: Start the system
    pump->Start();
    sensor->Start();
    
    // Act: Inject Fault (Air Bubble)
    state->SetAirDetected(true);
    
    // Wait for Sensor Loop to catch it (50ms poll rate)
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Assert: System should be in ALARM state
    EXPECT_EQ(state->GetMode(), SystemMode::ALARM_AIR_IN_LINE);
}

// 2. Verify Traceability: RISK-02 / SRS-SAFE-002 (The Watchdog)
TEST_F(SafetyTest, Watchdog_Detects_Frozen_Thread) {
    // Arrange
    state->StartSystem(); // Set to RUNNING
    safety->Start();      // Start Watchdog
    
    // Act: We do NOT start the Sensor thread. 
    // This simulates the sensor thread crashing/freezing.
    
    // Wait for Watchdog Timeout (Threshold is 200ms)
    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    // Assert: Watchdog should have killed the system
    EXPECT_EQ(state->GetMode(), SystemMode::ALARM_WATCHDOG_FAIL);
}