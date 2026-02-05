# Risk Management File (ISO 14971 / IEC 62304)

## Hazard Analysis
**Hazard:** Air Embolism (Patient receives air into vein).
**Severity:** Catastrophic (5)
**Probability:** Occasional (3)

| Risk ID | Failure Mode | Cause | Initial Risk | Risk Control Measure | Residual Risk |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **RISK-01** | Pump continues running when air is present. | Sensor failure or Software Logic Error. | Unacceptable | **RC-001**: Implementation of High-Priority Safety Interrupt for AIL Signal. | Acceptable |
| **RISK-02** | Sensor thread hangs/freezes, failing to report air. | Thread deadlock or infinite loop. | Unacceptable | **RC-002**: Independent "Safety Executive" Watchdog thread. | Acceptable |