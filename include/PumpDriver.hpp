#pragma once
#include "SharedState.hpp"
#include <thread>
#include <atomic>
#include <chrono>

/**
 * @class PumpDriver
 * @brief Simulates the motor hardware.
 * @note Implements SRS-FUNC-001.
 */
class PumpDriver {
private:
    SharedState& m_state;
    std::atomic<bool> m_running;
    std::thread m_workerThread;

    void WorkerLoop() {
        while (m_running) {
            // Check if we are in a Safe State (Alarm)
            // If Alarm is active, the motor MUST NOT run.
            if (m_state.GetMode() != SystemMode::RUNNING) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                continue;
            }

            // Simulate Pumping Action
            std::cout << "[PumpDriver] Pumping fluid..." << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }

public:
    // Dependency Injection of SharedState
    PumpDriver(SharedState& state) : m_state(state), m_running(false) {}

    ~PumpDriver() {
        Stop();
    }

    void Start() {
        m_running = true;
        m_workerThread = std::thread(&PumpDriver::WorkerLoop, this);
    }

    void Stop() {
        m_running = false;
        if (m_workerThread.joinable()) {
            m_workerThread.join();
        }
    }
};