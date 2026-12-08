# DDEECPN Template

## Software layers

The application is organized as four layers. The diagram is ordered from the
hardware-facing base at the bottom to the test configuration interface at the
top:

```mermaid
flowchart BT
    Drivers["Drivers<br/>Base drivers for hardware modules"]
    SMM["SMM — State Management and Monitoring<br/>Enables monitoring for selected device states"]
    NeuroTests["NeuroTests<br/>State machines for each neuropsychological test"]
    TestConfiguration["TestConfiguration<br/>Configures master/slave role and selected test"]

    Drivers --> SMM --> NeuroTests --> TestConfiguration
```

### Source folders

```text
src/
├── Drivers/
│   ├── HAL/
│   ├── BLE.h
│   ├── CaptiveTouch.h
│   ├── ExternalStorage.h
│   ├── IMU.h
│   ├── LED.h
│   ├── Screen.h
│   ├── Speaker.h
│   └── VibrationMotor.h
├── SMM/
│   ├── OrientationState.h
│   ├── PositionState.h
│   └── TouchState.h
├── NeuroTests/
│   ├── Corsi.h
│   └── WasiBD.h
├── TestConfiguration/
│   └── DeviceConfiguration.h
└── main.c
```

| Layer | Responsibility |
| --- | --- |
| **Drivers** | Provides the base drivers used to work with hardware modules. |
| **SMM** | Exposes functionality for monitoring selected device states. |
| **NeuroTests** | Implements the state machine for each neuropsychological test. |
| **TestConfiguration** | Exposes functionality to configure the device as master or slave and select the test to run. |
