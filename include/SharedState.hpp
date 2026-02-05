#pragma once
#include <mutex>
#include <atomic>
#include <iostream>

// System States for the State Machine
enum class SystemMode {
    IDLE,
    RUNNING,
    ALARM_AIR_IN_LINE,
    ALARM_WATCHDOG_FAIL
};

/**
 * @class SharedState
 * @brief Thread-safe data store for the system status.
 * @note Implements SRS-INT-001 (Deterministic Memory - no heap allocs here).
 */
class SharedState {
private:
    std::mutex m_mutex;             // Protects shared data
    SystemMode m_currentMode;
    bool m_airDetected;

public:
    SharedState() : m_currentMode(SystemMode::IDLE), m_airDetected(false) {}
    void StartSystem() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_currentMode == SystemMode::IDLE) {
        m_currentMode = SystemMode::RUNNING;
        std::cout << "[System] Mode transition: IDLE -> RUNNING" << std::endl;
    }
    }
    // Implements SRS-SAFE-001: Set Safe State (Alarm)
    void SetAlarm(SystemMode alarmType) {
        std::lock_guard<std::mutex> lock(m_mutex); // RAII Lock
        m_currentMode = alarmType;
        // In a real device, we would disable hardware interrupts here
        std::cerr << "!!! CRITICAL ALARM TRIGGERED: " << (int)alarmType << " !!!" << std::endl;
    }

    // Thread-Safe Getter
    SystemMode GetMode() {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_currentMode;
    }

    // Implements SRS-FUNC-002: Sensor updates this
    void SetAirDetected(bool detected) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_airDetected = detected;
    }

    bool IsAirDetected() {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_airDetected;
    }
};