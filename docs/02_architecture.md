P# Software Architecture Design
**Project:** Simulated Infusion Pump Core
**Standard:** IEC 62304

## 1. High-Level Architecture (HLA)
The system follows a **Multi-Threaded Control Pattern** with a dedicated **Safety Executive**. This ensures that failure in a functional thread (e.g., infinite loop in the Sensor Driver) does not prevent the system from entering a Safe State.

```mermaid
graph TD
    subgraph NonCritical [Non-Critical Scope]
        UI[UI / Console]
    end

    subgraph SafetyScope [Class C Safety Scope]
        Safety[Safety Executive - Watchdog]
    end

    subgraph DataPlane [Shared Memory Space]
        Shared[Shared State - Mutex Protected]
    end

    subgraph WorkerPlane [Worker Threads]
        Pump[Pump Driver]
        Sensor[Sensor Driver]
    end

    %% Relationships
    UI-->|Log Request|Shared
    Safety-->|Monitor & Kill|Pump
    Safety-->|Monitor & Kill|Sensor
    Pump-->|Poll Mode|Shared
    Sensor-->|Write Alarm|Shared

    %% Styling
    style Watchdog fill:#ffcccc,stroke:#cc0000,stroke-width:2px,color:#000
    style Shared fill:#e6f3ff,stroke:#3366cc,stroke-width:2px,color:#000
    style UI fill:#f9f9f9,stroke:#333,stroke-width:1px,color:#000
    style Pump fill:#f9f9f9,stroke:#333,stroke-width:1px,color:#000
    style Sensor fill:#f9f9f9,stroke:#333,stroke-width:1px,color:#000
```