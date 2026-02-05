# Traceability Matrix
**Project:** Simulated Infusion Pump Core
**Standard:** IEC 62304 Class C

## 1. Requirement to Verification Trace
*Links Functional Requirements to the Architecture modules that implement them and the Tests that verify them.*

| Requirement ID | Description | Implemented In (Module) | Verified By (Test ID) | Status |
| :--- | :--- | :--- | :--- | :--- |
| **SRS-FUNC-001** | Pump Motor Control | `PumpDriver` | `TEST_FUNC_001_PumpActuation` | PASS |
| **SRS-FUNC-002** | Air-In-Line Detection | `SensorDriver` | `TEST_FUNC_002_SensorReading` | PASS |
| **SRS-FUNC-003** | Console Logging | `SharedState` | `TEST_FUNC_003_LogFormat` | PASS |

## 2. Risk Control Traceability
*Links Hazards (Risk Analysis) to the specific Code/Safety Logic that mitigates them.*

| Risk ID | Hazard Description | Risk Control ID | Safety Requirement | Implemented In | Verified By |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **RISK-01** | Air Embolism (Pump runs with air) | **RC-001** | `SRS-SAFE-001` | `SensorDriver::WorkerLoop` | `TEST_SAFE_001_AirStop` |
| **RISK-02** | Sensor Thread Freeze | **RC-002** | `SRS-SAFE-002` | `SafetyExecutive::WatchdogLoop` | `TEST_SAFE_002_WatchdogTrigger` |
| **RISK-02** | Sensor Thread Freeze (Safe State) | **RC-003** | `SRS-SAFE-003` | `SafetyExecutive::WatchdogLoop` | `TEST_SAFE_003_SafeStateLatch` |

## 3. Architecture Trace
*Links Interface Requirements to Coding Standards.*

| Requirement ID | Description | Architectural Constraint | Verified By |
| :--- | :--- | :--- | :--- |
| **SRS-INT-001** | Deterministic Memory | No `new`/`malloc` after init | `CodeReview_CHECK_01` |