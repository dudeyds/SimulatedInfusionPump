#pragma once
#include "SharedState.hpp"
#include <thread>
#include <atomic>
#include <chrono>

/**
 * @class SensorDriver
 * @brief Simulates the Air-In-Line Sensor.
 * @note Implements SRS-FUNC-002.
 */
class SensorDriver {
private:
    SharedState& m_state;
    std::atomic<bool> m_running;
    std::atomic<long long> m_lastHeartbeat; // For Watchdog
    std::thread m_workerThread;

    void WorkerLoop() {
        while (m_running) {
            // Update Heartbeat (current timestamp in ms)
            auto now = std::chrono::steady_clock::now();
            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
            m_lastHeartbeat = ms;

            // Simulate Sensor Check logic
            // In a real system, we read an ADC value here
            if (m_state.IsAirDetected()) {
                // Implements SRS-SAFE-001: Immediate Alarm if Air Detected
                m_state.SetAlarm(SystemMode::ALARM_AIR_IN_LINE);
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    }

public:
    SensorDriver(SharedState& state) : m_state(state), m_running(false), m_lastHeartbeat(0) {}

    ~SensorDriver() {
        Stop();
    }

    void Start() {
        m_running = true;
        m_workerThread = std::thread(&SensorDriver::WorkerLoop, this);
    }

    void Stop() {
        m_running = false;
        if (m_workerThread.joinable()) {
            m_workerThread.join();
        }
    }

    // Helper for Watchdog to read heartbeat
    long long GetLastHeartbeat() const {
        return m_lastHeartbeat;
    }
};