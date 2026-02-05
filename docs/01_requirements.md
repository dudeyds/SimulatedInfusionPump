P# Software Requirements Specification (SRS)
**Project:** Simulated Infusion Pump Core
**Class:** IEC 62304 Class C (High Risk)

## 1. Functional Requirements (FUNC)
| ID | Requirement | Source |
| :--- | :--- | :--- |
| **SRS-FUNC-001** | The system shall simulate a fluid delivery motor running at a configured rate. | Product Spec |
| **SRS-FUNC-002** | The system shall simulate an Air-In-Line (AIL) sensor that outputs a boolean state. | Product Spec |
| **SRS-FUNC-003** | The system shall log all operational state changes to the consoAle. | Debugging |

## 2. Safety Requirements (SAFE)
*Derived from Risk Management Plan (Hazard: Air Embolism)*

| ID | Requirement | Risk Control ID |
| :--- | :--- | :--- |
| **SRS-SAFE-001** | **[CRITICAL]** The system shall stop the Pump Motor within 50ms if the AIL Sensor detects air. | RC-001 |
| **SRS-SAFE-002** | **[CRITICAL]** The system shall implement a "Watchdog" thread that monitors the health of the Sensor Thread. | RC-002 |
| **SRS-SAFE-003** | The system shall enter a "Safe State" (Motor Off, Alarm On) if the Watchdog detects a thread freeze. | RC-003 |

## 3. Interface Requirements (INT)
| ID | Requirement |
| :--- | :--- |
| **SRS-INT-001** | The application shall be strictly strictly deterministic (no dynamic memory allocation after initialization). | Coding Standard |