#pragma once
#include "SharedState.hpp"
#include "PumpDriver.hpp"
#include "SensorDriver.hpp"
#include <thread>
#include <iostream>

/**
 * @class SafetyExecutive
 * @brief The "Class C" Safety Monitor.
 * @note Implements SRS-SAFE-002 and SRS-SAFE-003.
 */
class SafetyExecutive {
private:
    SharedState& m_state;
    const SensorDriver& m_sensor; // Read-only access to sensor
    PumpDriver& m_pump;           // Control access to pump
    std::atomic<bool> m_running;
    std::thread m_watchdogThread;

    void WatchdogLoop() {
        while (m_running) {
            auto now = std::chrono::steady_clock::now();
            auto currentMs = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
            
            // CHECK 1: Is the Sensor thread alive?
            long long lastSeen = m_sensor.GetLastHeartbeat();
            
            // Implements SRS-SAFE-002: Watchdog Timeout Limit
            if ((currentMs - lastSeen) > 200) { // 200ms Timeout
                // Implements SRS-SAFE-003: Transition to Safe State
                std::cerr << "!!! SAFETY WATCHDOG TIMEOUT: Sensor Thread Frozen !!!" << std::endl;
                m_state.SetAlarm(SystemMode::ALARM_WATCHDOG_FAIL);
                m_pump.Stop(); // HARD STOP of the motor
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(10)); // High frequency check
        }
    }

public:
    SafetyExecutive(SharedState& state, const SensorDriver& sensor, PumpDriver& pump)
        : m_state(state), m_sensor(sensor), m_pump(pump), m_running(false) {}

    ~SafetyExecutive() {
        Stop();
    }

    void Start() {
        m_running = true;
        m_watchdogThread = std::thread(&SafetyExecutive::WatchdogLoop, this);
    }

    void Stop() {
        m_running = false;
        if (m_watchdogThread.joinable()) {
            m_watchdogThread.join();
        }
    }
};