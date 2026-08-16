# Automotive ECU Sensor Monitoring System

## 📋 Project Overview

This project implements an **Electronic Control Unit (ECU) Sensor Monitoring System** for automotive applications. It simulates a real-time vehicle diagnostic platform capable of monitoring multiple engine and vehicle sensors, validating their readings, and managing system state transitions based on sensor health conditions.

**Project Code:** Hito_01  
**Language:** C++  
**Platform:** Linux  

---

## 🎯 Objectives

- **Real-time Sensor Monitoring:** Continuously track vehicle sensor readings (speed, RPM, temperature, acceleration, voltage)
- **Data Validation:** Implement gateway ECU validity checks to ensure sensor data integrity
- **State Management:** Transition between ECU operational states based on sensor health
- **Intelligent Diagnostics:** Detect warning and critical conditions with multi-sensor correlation logic
- **User Interface:** Provide interactive menu-driven interface for system control and diagnostics

---

## 🔧 Core Features

### 1. **Sensor Management**
The system monitors **5 critical sensors** with independent operating ranges and error thresholds:

| Sensor | Unit | Normal Range | Warning Threshold | Critical Threshold |
|--------|------|--------------|------------------|-------------------|
| **Velocidad (Speed)** | km/h | 0 - 250 | 5% error margin | 10% error margin |
| **RPM** | rpm | 0 - 8000 | 6000+ | 7000+ |
| **Temperatura (Temperature)** | °C | -40 to 150 | 100-110°C | >110°C |
| **Aceleración (Acceleration)** | % | 0 - 100 | ±5% variance | ±10% variance |
| **Voltaje (Voltage)** | V | 11 - 16 | 11-12V | <11V |

### 2. **Sensor Data Structure**
```cpp
struct Sensor {
    string name;                      // Sensor identifier
    float value;                      // Current reading
    float minValue, maxValue;         // Operating range
    float normal2WarningValue;        // Warning threshold
    float warning2CritialValue;       // Critical threshold
    string unit;                      // Measurement unit
    bool gatewayValidity;             // Validity status
    string controlECUMessage;         // Diagnostic message
};
```

### 3. **ECU State Management**
The system implements a state machine with six distinct states:

```
INIT → SELF_TEST → OPERATIONAL → [DEGRADED | SAFE_STATE] → SHUTDOWN
```

| State | Description | Behavior |
|-------|-------------|----------|
| **INIT** | Initialization phase | System startup |
| **SELF_TEST** | Diagnostic self-check | Pre-operational validation |
| **OPERATIONAL** | Normal operation | All sensors nominal |
| **DEGRADED** | Reduced capacity | 1+ warning conditions detected |
| **SAFE_STATE** | Critical mode | Critical fault detected, limited operations |
| **SHUTDOWN** | System offline | Graceful termination |

### 4. **Sensor Validation Logic**

#### Gateway ECU Validity Check
```cpp
bool gatewayECUValidity(Sensor sensor)
{
    return (value >= minValue && value <= maxValue);
}
```
Ensures sensor readings fall within acceptable operating ranges.

#### Control ECU Multi-Sensor Validation
- **Speed & RPM Correlation:** Speed is expected to maintain ~40% of RPM/80 centerpoint
- **Acceleration Correlation:** Acceleration should align with RPM-derived expected values
- **Voltage Monitoring:** Independent thresholds for battery health
- **Temperature Monitoring:** Independent thermal management checks

---

## 🏗️ Project Structure

```
Hito_01/
├── README.md                    # This documentation
├── Hito_01.cpp                  # Main source file
└── build/
    └── Debug/
        └── outDebug            # Debug executable
```

### Key Components

1. **Main Function** - User interaction loop and state management
2. **Menu System** - Operational and critical mode menus
3. **Validation Functions** - Gateway and control ECU checks
4. **Display Functions** - Formatted status reporting
5. **State Handlers** - ECU state transitions

---

## 🚀 Getting Started

### Prerequisites
- **Compiler:** GCC or Clang (C++11 or higher)
- **Build Tools:** Make or manual compilation
- **OS:** Linux/Unix environment

### Build Instructions

#### Option 1: Using GCC (Recommended)
```bash
cd /home/palmer/Documents/CPP_Automotriz/Hito_01
gcc -g Hito_01.cpp -o build/Debug/outDebug -std=c++11
```

#### Option 2: Using Clang
```bash
clang++ -g Hito_01.cpp -o build/Debug/outDebug
```

#### Option 3: Using VS Code Build Task
```bash
# Press Ctrl+Shift+B in VS Code to run the default build task
```

### Running the Application

```bash
./build/Debug/outDebug
```

---

## 📖 User Guide

### Main Menu (Operational Mode)
```
1. Ingresar valores de seniales    → Input sensor readings
2. Mostrar estado del sistema       → Display system status
3. Reiniciar sistema               → Restart ECU to INIT state
4. Salir                           → Exit application
```

### Critical Mode Menu
When system enters SAFE_STATE, menu is restricted:
```
2. Mostrar estado del sistema       → Display system status (limited)
3. Reiniciar sistema               → Restart ECU
4. Salir                           → Exit application
```

### Operation Workflow

1. **System Boot:** Starts in INIT state, transitions to SELF_TEST
2. **Enter Values:** Select option 1 to input sensor readings
3. **Validation:** System validates each sensor:
   - Gateway check: within operational range?
   - Control check: within warning/critical thresholds?
4. **State Transition:** Based on validation results:
   - 0 warnings/criticals → OPERATIONAL
   - 1+ warnings, 0 criticals → DEGRADED
   - 1+ criticals → SAFE_STATE (limited operations)
5. **Monitor Status:** View real-time sensor status and detected conditions
6. **Recovery:** Restart system to recover from SAFE_STATE

---

## 🔍 Validation Logic Details

### Temperature & RPM (Direct Thresholds)
```
Normal:   value < normal2WarningValue
Warning:  normal2WarningValue ≤ value < warning2CriticalValue
Critical: value ≥ warning2CriticalValue
```

### Voltage (Inverse Thresholds)
```
Normal:   value ≥ warning2CriticalValue
Warning:  warning2CriticalValue < value < normal2WarningValue
Critical: value ≤ warning2CriticalValue
```

### Speed & Acceleration (Correlation-Based)
```
centerpoint = RPM / 80

For Acceleration:
  expected = centerpoint (%)
  error = |actual - expected|

For Speed:
  speedPercentage = speed × 0.4
  centerpoint = RPM / 80
  error = |speedPercentage - centerpoint|

Evaluation:
  0 ≤ error < 5%   → Valid
  5% ≤ error < 10% → Warning
  error ≥ 10%      → Critical
```

---

## 📊 Example Scenarios

### Scenario 1: Normal Operation
```
Input: Speed=50, RPM=5000, Temp=85°C, Accel=62%, Voltage=14V
Result: OPERATIONAL state, all sensors valid
```

### Scenario 2: Temperature Warning
```
Input: Speed=50, RPM=5000, Temp=105°C, Accel=62%, Voltage=14V
Result: DEGRADED state, warning detected for temperature
```

### Scenario 3: Critical RPM with Voltage Issue
```
Input: Speed=50, RPM=7500, Temp=115°C, Accel=95%, Voltage=10V
Result: SAFE_STATE (critical), system limited operations
```

---

## 🛠️ Technical Details

### Language Features Used
- **Enums:** ECU state management
- **Structs:** Sensor data encapsulation
- **Vectors:** Dynamic sensor array management
- **String Handling:** Multi-language support (Spanish/English)
- **Input/Output:** Interactive console I/O with formatted output
- **Control Flow:** Switch/case state machine, loops

### Libraries
- `<iostream>` - Standard I/O operations
- `<vector>` - Dynamic sensor collection
- `<string>` - Text manipulation
- `<iomanip>` - Formatted output alignment
- `<cstdlib>`, `<ctime>` - System utilities
- `<thread>`, `<chrono>` - Timing utilities (prepared for async operations)

### Memory Management
- Stack-allocated structs for sensor definitions
- Vector-based dynamic sensor storage
- RAII principles for resource cleanup
- No dynamic memory allocation (no pointers)

---

## 🐛 Debugging

### Enabling Debug Output
Uncomment debug cout statements in `controlECUValidateSensors()` function:
```cpp
//cout << "[DEBUG] controlECUValidateSensors ..." << endl;
//cout << "[DEBUG - WARNING]" << sensor.name << " ..." << endl;
```

### Build with Debug Symbols
```bash
gcc -g Hito_01.cpp -o build/Debug/outDebug
```

The `-g` flag includes debug symbols for GDB debugging:
```bash
gdb ./build/Debug/outDebug
```

---

## 🎓 Learning Outcomes

This project demonstrates:
- **Embedded Systems Programming:** Real-time sensor monitoring patterns
- **State Machines:** ECU state management and transitions
- **Data Validation:** Multi-level data integrity checks
- **Control Systems:** Threshold-based decision making
- **User Interface:** Interactive menu-driven application
- **Automotive Standards:** Vehicle diagnostics and ECU behavior

---

## 📝 Notes & Future Enhancements

### Current Limitations
- Single-threaded synchronous operation
- Console-only user interface
- Manual sensor input (no hardware integration)
- In-memory data storage (no persistence)

### Potential Enhancements
- [ ] Hardware sensor integration via GPIO/CAN bus
- [ ] Data logging to persistent storage
- [ ] Multi-threaded real-time monitoring
- [ ] Web-based dashboard interface
- [ ] Advanced fault diagnostics
- [ ] Predictive maintenance analytics
- [ ] CAN (Controller Area Network) protocol support

---

## 📞 Support & Documentation

### File Organization
- Main implementation: `Hito_01.cpp`
- Build output: `build/Debug/outDebug`
- Documentation: This README.md

### Quick Reference
| Task | Command |
|------|---------|
| Compile | `gcc -g Hito_01.cpp -o build/Debug/outDebug` |
| Run | `./build/Debug/outDebug` |
| Debug | `gdb ./build/Debug/outDebug` |
| Clean | `rm build/Debug/outDebug` |

---

## 📄 License & Author Information

**Project:** CPP_Automotriz - Hito_01  
**Status:** Active Development  
**Version:** 1.0  

---

**Last Updated:** August 2026  
*For inquiries or contributions, refer to project documentation.*
