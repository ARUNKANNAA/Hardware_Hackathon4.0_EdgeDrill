# Edge Drill

### AI-Powered Drill Bit Wear and Breakage Detection Using TinyML

**Hardware Hackathon 4.0 | Team 12**

---

## 📌 Project Overview

Edge Drill is an intelligent drilling machine that combines embedded systems, Tiny Machine Learning (TinyML), mechanical automation, and Generative AI to enable real-time machine condition monitoring and predictive maintenance.

The machine is constructed using a DC motor, custom 3D-printed components, and a laser-cut acrylic enclosure.

A GLYPH ESP32-C3-based teaching pendant controls the linear movement of the drilling mechanism, while a GLYPH ESP32-S3 processes sensor data and performs onboard machine learning inference.

An NFC-enabled web application provides access to a Gemma LLM-powered chatbot for troubleshooting, operational guidance, and maintenance assistance.

---

## 🎯 Problem Statement

Drill bits used in PCB manufacturing and CNC machining undergo progressive wear and can break unexpectedly during operation.

Undetected tool failure can result in:

- Missing holes
- Incorrect hole dimensions
- Damaged workpieces
- Increased material wastage
- Unexpected machine downtime
- Rejection of entire production batches
- Increased maintenance costs

Edge Drill aims to develop an affordable retrofit monitoring system capable of detecting abnormal drilling behaviour, identifying potential tool failures, and notifying operators before further defective parts are produced.

---

## 💡 Proposed Solution

Edge Drill combines mechanical automation, sensor-based monitoring, and Edge AI to provide an intelligent drilling platform.

The proposed system:

- Monitors machine vibration in real time.
- Measures temperature, humidity, and electrical current.
- Classifies machine operating conditions using TinyML.
- Provides manual linear movement through a teaching pendant.
- Supports machine status visualization through an OLED display.
- Provides NFC-based access to an AI maintenance assistant.
- Supports offline machine learning inference.

---

## 👥 Target Users

- PCB manufacturing industries
- CNC machine operators
- Small-scale manufacturing workshops
- Industrial maintenance technicians
- Engineering students
- Research laboratories
- Makers and prototyping centres

---

## 🚀 Key Features

- 🧠 TinyML-based fault classification
- 📊 Real-time sensor monitoring
- 🎮 Teaching pendant control
- ⚙️ Servo-based linear movement
- 📱 NFC-enabled web application access
- 🤖 Gemma LLM-powered chatbot
- 🖥️ OLED display support
- 🔌 Offline Edge AI inference
- 🛠️ Custom-designed sensor PCB
- 🖨️ 3D-printed mechanical structure
- 🔩 Laser-cut acrylic enclosure
- 💰 Cost-effective and modular design

---

## 🏗️ System Architecture

```mermaid
flowchart TD
    A[Teaching Pendant] --> B[GLYPH ESP32-C3]
    B --> C[MG90S Servo Motor]
    C --> D[Linear Movement]
    D --> E[DC Motor Drilling Machine]

    E --> F[MPU6050 Vibration Sensor]
    E --> G[DHT11 Temperature Sensor]
    E --> H[ACS712 Current Sensor]

    F --> I[GLYPH ESP32-S3]
    G --> I
    H --> I

    I --> J[Vibration Feature Extraction]
    J --> K[TinyML Random Forest]

    K --> L[IDLE]
    K --> M[HEALTHY]
    K --> N[FAILING]

    L --> O[OLED Display and Operator Alerts]
    M --> O
    N --> O

    P[NFC Tag] --> Q[Smartphone]
    Q --> R[Web Application]
    R --> S[Gemma LLM Chatbot]
    S --> T[Maintenance and Troubleshooting Assistance]
```

---

## ⚙️ Hardware Components

| Component | Function |
|---|---|
| GLYPH ESP32-S3 | Sensor processing and TinyML inference |
| GLYPH ESP32-C3 | Teaching pendant controller |
| MPU6050 | Three-axis vibration monitoring |
| DHT11 | Temperature and humidity monitoring |
| ACS712 | Electrical current monitoring |
| MG90S Servo Motor | Linear movement |
| 130-type DC Motor | Drill rotation |
| OLED Display | Machine status visualization |
| Push Buttons | Manual machine control |
| SI2302 MOSFET | Motor switching |
| M7 Diode | Inductive protection |
| NFC Tag | AI chatbot access |
| CAT PCB | Sensor integration |
| 3D-Printed Parts | Mechanical structure |
| Acrylic Enclosure | Mechanical and electronic housing |

---

## 🔌 Wiring Connections

### GLYPH ESP32-S3 – Sensor Connections

| Sensor | Terminal | GPIO / Connection |
|---|---|---|
| MPU6050 | SDA | GPIO 4 |
| MPU6050 | SCL | GPIO 5 |
| MPU6050 | VCC | 3.3V |
| MPU6050 | GND | GND |
| DHT11 | DATA | GPIO 6 |
| DHT11 | VCC | 3.3V |
| DHT11 | GND | GND |
| ACS712 | OUT | GPIO 2 through voltage conditioning |
| ACS712 | VCC | Rated 5V supply |
| ACS712 | GND | GND |

### MPU6050 Configuration

| Parameter | Value |
|---|---|
| Communication | I2C |
| Device Address | 0x68 |
| SDA | GPIO 4 |
| SCL | GPIO 5 |
| Accelerometer Range | ±8g |
| I2C Clock | 400 kHz |
| Model Sampling Rate | 688 Hz |

### GPIO Definitions

```cpp
#define SDA_PIN 4
#define SCL_PIN 5
#define DHT_PIN 6
#define ACS_PIN 2

#define MPU_ADDR 0x68
#define DHT_TYPE DHT11
```

### CAT PCB Connections

| Component | PCB Label | Controller Pad |
|---|---|---|
| MPU6050 SDA | SDA | 27 |
| MPU6050 SCL | SCL | 28 |
| DHT11 DATA | D6 | 24 |
| Current Sensor | D2 | 25 |
| Power Supply | 3.3V | 2 |
| Ground | GND | 4 |

### GLYPH ESP32-C3 – Teaching Pendant

| Component | Function |
|---|---|
| Push Button 1 | Upward movement |
| Push Button 2 | Downward movement |
| Push Button 3 | Stop movement |
| MG90S Servo | Linear feed control |
| OLED Display | Machine status |
| MOSFET | Motor switching |

> [!WARNING]
> The existing CAT PCB provides 3.3V to the current sensor connector.
> A standard ACS712 requires a rated 5V supply and suitable output
> voltage conditioning to protect the ESP32 ADC.
> Verify the motor driver ratings, servo power supply, and C3 GPIO
> assignments before operation.

---

## 🧠 TinyML Implementation

Edge Drill uses a Random Forest machine learning model deployed directly on the GLYPH ESP32-S3.

The model processes vibration measurements from the MPU6050 and classifies the operating condition of the drilling machine.

### Machine Health Classification

| Status | Description |
|---|---|
| ⚪ IDLE | Machine is stationary |
| 🟢 HEALTHY | Normal drilling behaviour |
| 🔴 FAILING | Abnormal vibration or potential fault |

### Dataset Distribution

| Classification | Recordings |
|---|---:|
| Failing | 42 |
| Healthy | 34 |
| Idle | 25 |
| Unlabelled testing | 9 |
| **Total** | **110** |

### Feature Extraction

The model extracts 15 statistical features from three acceleration axes.

- Mean acceleration
- Standard deviation
- Mean absolute acceleration
- Mean absolute successive difference
- Signal clipping frequency

### Machine Learning Pipeline

```text
Sensor Data Collection
          |
          v
 Data Preprocessing
          |
          v
 Feature Extraction
          |
          v
Random Forest Training
          |
          v
   Cross Validation
          |
          v
 Arduino Library Export
          |
          v
 ESP32-S3 Deployment
          |
          v
 Real-Time Classification
```

### Model Performance

| Parameter | Value |
|---|---|
| Algorithm | Random Forest |
| Decision Trees | 31 |
| Maximum Tree Depth | 4 |
| Training Recordings | 101 |
| Unlabelled Recordings | 9 |
| Input Channels | 3 |
| Extracted Features | 15 |
| Sampling Frequency | 688 Hz |
| Samples per Window | 100 |
| Window Duration | Approximately 145 ms |
| Input Buffer | 1,200 bytes |
| Shuffled 5-Fold Accuracy | 94.06% |
| Ordered 5-Fold Accuracy | 84.16% |
| Internet Required for Inference | No |

> [!NOTE]
> Accuracy values are obtained through cross-validation on the
> collected dataset. Independent physical machine validation is pending.
> The current model uses vibration data for classification.
> Temperature and current are monitored separately.

---

## 🤖 Gemma AI Chatbot

Edge Drill incorporates a web-based AI assistant powered by Google's Gemma Large Language Model.

The chatbot provides assistance with:

- Machine operating procedures
- Drill bit maintenance
- Fault troubleshooting
- Preventive maintenance
- Sensor-related queries
- Equipment safety guidelines
- Drilling recommendations

### NFC Integration

An NFC tag attached to the machine provides convenient access to the chatbot.

```text
       Tap NFC Tag
            |
            v
   Open Web Application
            |
            v
      Gemma AI Model
            |
            v
   Maintenance Assistance
```

### Example User Queries

- Why is my drilling machine vibrating excessively?
- How can I identify a worn drill bit?
- When should I replace the drill bit?
- What causes excessive motor current?
- How can I reduce drilling machine vibration?
- What maintenance should I perform regularly?

---

## 🎮 Teaching Pendant

The teaching pendant is powered by the GLYPH ESP32-C3 and provides manual control over the drilling machine's linear movement.

### Proposed Controls

| Button | Operation |
|---|---|
| UP | Move drill upward |
| DOWN | Move drill downward |
| STOP | Stop linear movement |

The pendant enables controlled positioning of the drilling mechanism and simplifies machine operation.

Mechanical travel limits and independent emergency-stop protection should be verified before operation.

---

## 🛠️ Build Steps

### Step 1 – Mechanical Design

- Design the drilling machine structure using CAD software.
- Design the drill motor mounting assembly.
- Design the servo-based linear movement mechanism.
- Design the electronic enclosure.

### Step 2 – Mechanical Fabrication

- 3D-print the mechanical components.
- Laser-cut the 3 mm acrylic enclosure.
- Assemble the frame using screws and nuts.
- Install the drill motor and servo mechanism.
- Verify mechanical alignment and movement.

### Step 3 – PCB Assembly

- Fabricate the custom CAT PCB.
- Solder resistors and header pins.
- Mount the GLYPH ESP32-S3.
- Connect the MPU6050, DHT11, and current sensor.
- Verify electrical continuity and supply voltages.

### Step 4 – Teaching Pendant Development

- Connect push buttons to the GLYPH ESP32-C3.
- Connect the servo control signal.
- Program upward and downward movement.
- Configure movement limits and stop controls.
- Test the mechanism with the drill motor disconnected.

### Step 5 – Sensor Data Collection

Collect sensor data under different machine operating conditions.

```text
accX,accY,accZ,current,temperature
```

Example data format:

```csv
46.716,-78.453,78.451,24.338,24.6
-78.453,78.451,67.028,24.338,24.6
78.451,78.451,-78.453,24.338,24.6
```

### Step 6 – Machine Learning Training

- Collect and label the sensor dataset.
- Export the dataset from Edge Impulse.
- Extract statistical vibration features.
- Train the Random Forest classifier using Python.
- Validate the model using five-fold cross-validation.
- Convert the trained model into C++ header files.
- Package the model as an Arduino library.

### Step 7 – Firmware Deployment

- Install Arduino IDE.
- Install the ESP32 development board package.
- Install the required sensor libraries.
- Import the CatTinyML ZIP library.
- Configure the GLYPH ESP32-S3.
- Upload the monitoring firmware.
- Verify sensor communication and predictions.

### Step 8 – Chatbot and NFC Integration

- Develop the web application.
- Integrate the Gemma language model.
- Configure maintenance-related chatbot instructions.
- Generate the chatbot URL.
- Write the URL to the NFC tag.
- Test smartphone accessibility.

### Step 9 – System Validation

- Verify sensor calibration.
- Test normal drilling conditions.
- Test abnormal vibration detection.
- Evaluate model predictions.
- Validate drill bit wear detection.
- Evaluate failure detection across independent drilling cycles.

---

## 💻 Software Requirements

| Software | Purpose |
|---|---|
| Arduino IDE | Firmware development |
| ESP32 Arduino Core | Microcontroller programming |
| Python | Machine learning development |
| Edge Impulse | Dataset collection and export |
| Scikit-learn | Random Forest training |
| NumPy | Numerical data processing |
| Gemma LLM | AI chatbot |
| KiCad-compatible Gerbers | PCB fabrication |
| CAD Software | Mechanical design |

---

## 📚 Required Arduino Libraries

- CatTinyML
- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- Wire.h (built-in)
- Arduino.h (built-in)

The MPU6050 is accessed directly through I2C registers without requiring the Adafruit MPU6050 library.

---

## 📥 Installation

### 1. Install ESP32 Board Support

Open Arduino IDE and navigate to:

```text
Tools → Board → Boards Manager
```

Search for and install:

```text
esp32 by Espressif Systems
```

### 2. Install TinyML Library

Navigate to:

```text
Sketch → Include Library → Add .ZIP Library
```

Select:

```text
CatTinyML.zip
```

### 3. Install Sensor Libraries

Open Library Manager and install:

```text
DHT sensor library by Adafruit
Adafruit Unified Sensor
```

### 4. Board Configuration

| Setting | Value |
|---|---|
| Board | ESP32S3 Dev Module |
| Flash Size | 4 MB |
| PSRAM | Disabled (optional for this model) |
| Serial Baud Rate | 115200 |
| USB CDC On Boot | Enabled when using native USB |

### 5. Upload Firmware

Open the live monitoring example:

```text
File → Examples → CatTinyML → GlyphMonitor
```

Select the correct COM port and upload the firmware.

Open Serial Monitor at 115200 baud.

---

## 📟 Expected Serial Monitor Output

Illustrative output:

```text
GLYPH S3 | MPU6050 SDA 4 SCL 5 | DHT 6 ADC 2

IDLE score 1.00 | 27.0 C 65 %RH | ADC 1650.0 mV

HEALTHY score 0.96 | 29.0 C 63 %RH | ADC 1750.0 mV

FAILING score 0.91 | 35.0 C 60 %RH | ADC 1950.0 mV
```

The classification scores are model outputs and should not be interpreted as calibrated probabilities.

---

## 📦 Bill of Materials (BOM)

### Purchased Electronic Components

| No. | Component | Quantity | Cost |
|---|---|---:|---:|
| 1 | GLYPH ESP32-S3 | 1 | ₹899 |
| 2 | GLYPH ESP32-C3 | 1 | ₹499 |
| 3 | DHT11 | 1 | ₹199 |
| 4 | MPU6050 | 1 | ₹299 |
| 5 | Current Sensor | 1 | ₹199 |
| 6 | OLED Display | 1 | ₹299 |
| 7 | Round Push Button | 3 | ₹57 |
| 8 | SI2302 MOSFET | 5 | ₹49 |
| 9 | M7 Diode | 5 | ₹6 |
| 10 | 10 kΩ 0805 Resistor | 10 | ₹19 |
| 11 | 2×40 Male Pin Header | 2 packs | ₹88 |
| 12 | BO Motor | 1 | ₹129 |
| | **Subtotal** | | **₹2,742** |

### Additional Purchased Components

| No. | Component | Quantity | Cost |
|---|---|---:|---:|
| 1 | Black DC Hookup Wire | 7 m | ₹140 |
| 2 | Black AC Wire | 1 m | ₹49 |
| 3 | M3 Hex Nut | 5 | ₹20 |
| 4 | 5 mm Neodymium Magnet | 4 | ₹100 |
| 5 | 600 mAh LiPo Battery | 1 | ₹299 |
| 6 | 18650 Li-ion Cell | 1 | ₹149 |
| 7 | M3 Screw 25 mm | 2 | ₹20 |
| 8 | M2 Screw 6 mm | 4 | ₹24 |
| | **Subtotal** | | **₹801** |

### Pending Components

| Component | Quantity | Estimated Cost |
|---|---:|---:|
| MG90S Servo Motor | 1 | ₹299 |
| Female Header Pins | 2 strips | ₹48 |
| CAT PCB R1 Resistor | 1 | TBD |
| 130-type DC Drill Motor | 1 | TBD |
| **Known Pending Cost** | | **₹347** |

> The BO motor is not a direct mechanical replacement for the intended
> drill motor. Female headers are optional when development boards are
> soldered directly.

---

## 🖨️ Mechanical Fabrication

### 3D Printing

| File Name | Job ID | Status | Cost |
|---|---|---|---:|
| 3d_drill.stl | HC-364 | ✅ Collected | ₹176.74 |
| UpSurge (1).stl | HC-218 | ✅ Collected | ₹549.18 |
| | | **Total** | **₹725.92** |

### Laser Cutting

| Parameter | Details |
|---|---|
| File | Acrylic_3mm_Drill_Enclosure_V6_Flush_Servo.dxf |
| Job ID | HC-394 |
| Material | Clear Acrylic |
| Thickness | 3 mm |
| Status | Cutting |
| Cost | ₹533.02 |

### Total Fabrication Cost

| Process | Cost |
|---|---:|
| 3D Printing | ₹725.92 |
| Laser Cutting | ₹533.02 |
| **Total** | **₹1,258.94** |

---

## 💰 Budget Summary

### Electronics Budget

| Description | Amount |
|---|---:|
| Allocated Budget | ₹5,000.00 |
| Electronic Components | ₹2,742.00 |
| Additional Components | ₹801.00 |
| Delivery Charges | ₹495.00 |
| **Total Spent** | **₹4,038.00** |
| Remaining Budget | ₹962.00 |
| Known Pending Purchases | ₹347.00 |
| **Remaining After Pending Purchases** | **₹615.00** |

### Workshop Budget

| Description | Amount |
|---|---:|
| Workshop Allocation (inferred) | ₹3,000.00 |
| 3D Printing | ₹725.92 |
| Laser Cutting | ₹533.02 |
| **Total Fabrication Expenses** | **₹1,258.94** |
| **Remaining Workshop Balance** | **₹1,741.06** |

### Overall Project Budget

| Description | Amount |
|---|---:|
| Combined Allocated Budget | ₹8,000.00 |
| Purchased Components | ₹3,543.00 |
| Delivery Charges | ₹495.00 |
| 3D Printing | ₹725.92 |
| Laser Cutting | ₹533.02 |
| **Total Expenditure** | **₹5,296.94** |
| Known Pending Expenses | ₹347.00 |
| **Projected Expenditure** | **₹5,643.94** |
| **Combined Remaining Balance** | **₹2,356.06** |

### Budget Distribution

```mermaid
pie title Edge Drill Project Budget
    "Purchased Components" : 3543
    "Delivery Charges" : 495
    "3D Printing" : 725.92
    "Laser Cutting" : 533.02
    "Known Pending Expenses" : 347
    "Remaining Balance" : 2356.06
```

**Projected Budget Utilization: 70.55%**

The component and workshop budgets are tracked separately. Unpriced components and additional fabrication expenses are excluded from the projected expenditure.

---

## 📂 Recommended Repository Structure

```text
Edge-Drill/
│
├── README.md
│
├── Firmware/
│   ├── GLYPH_S3/
│   │   ├── GlyphMonitor.ino
│   │   └── GlyphCheck/
│   │       └── GlyphCheck.ino
│   │
│   └── GLYPH_C3/
│       └── TeachingPendant.ino
│
├── TinyML/
│   ├── CatTinyML.zip
│   ├── CatTinyML.h
│   ├── forest.h
│   ├── train.py
│   └── predictions.csv
│
├── Dataset/
│   ├── training/
│   └── testing/
│
├── Hardware/
│   ├── CAT_PCB/
│   ├── Servo_PCB/
│   ├── Gerber_Files/
│   └── Wiring_Diagram/
│
├── Mechanical/
│   ├── STL/
│   │   ├── 3d_drill.stl
│   │   └── UpSurge.stl
│   └── DXF/
│       └── Drill_Enclosure.dxf
│
├── Chatbot/
│   ├── Frontend/
│   └── Backend/
│
├── Documentation/
│   ├── BOM/
│   └── Project_Report/
│
└── Images/
    ├── Prototype/
    ├── PCB/
    └── Assembly/
```

---

## 📈 Project Development Status

- [x] Problem identification
- [x] Component selection
- [x] Mechanical CAD design
- [x] 3D printing and collection
- [x] CAT PCB design
- [x] Sensor dataset collection
- [x] TinyML model training
- [x] Random Forest model validation
- [x] Arduino TinyML library development
- [x] ESP32-S3 monitoring firmware development
- [ ] Acrylic enclosure fabrication completion
- [ ] Final mechanical assembly
- [ ] MPU6050 communication verification
- [ ] Current sensor calibration
- [ ] Teaching pendant integration and validation
- [ ] OLED display integration
- [ ] NFC and Gemma chatbot end-to-end validation
- [ ] Real-time machine testing
- [ ] Drill bit wear and breakage validation

---

## ⚠️ Limitations

- Limited training data may affect classification accuracy.
- The current TinyML model relies on vibration data alone.
- Current and temperature measurements require further ML integration.
- MPU6050 readings may saturate during excessive vibration.
- DHT11 has limited accuracy and a slow response time.
- The 3D-printed structure may deform under heavy mechanical loads.
- The MG90S servo has limited torque and travel.
- The web-based chatbot requires access to its hosting server.
- Different drill speeds, materials, and bit sizes may require retraining.
- The current model cannot independently distinguish gradual wear from sudden breakage.
- Individual drilling-cycle identification requires further development.
- Physical machine classification accuracy remains to be validated.
- The prototype is not certified as an industrial safety system.

---

## 🔮 Future Scope

- [ ] Automatic drill bit breakage detection
- [ ] Progressive drill bit wear estimation
- [ ] Remaining Useful Life (RUL) prediction
- [ ] Automatic drilling-cycle identification
- [ ] Multisensor TinyML classification
- [ ] Real-time IoT monitoring dashboard
- [ ] Wireless communication between GLYPH C3 and S3
- [ ] Automatic fault notification
- [ ] Historical sensor data logging
- [ ] AI chatbot integration with live machine telemetry
- [ ] Independent emergency-stop system
- [ ] Industrial CNC machine compatibility
- [ ] Automatic tool replacement mechanism
- [ ] Cloud-based maintenance analytics

---

## 🌍 Applications

- PCB drilling machines
- CNC machining systems
- Smart manufacturing
- Predictive maintenance
- Industrial automation
- Tool condition monitoring
- Educational robotics
- Industry 4.0 demonstrations
- Small-scale manufacturing units

---

## 🏆 Innovation

Edge Drill integrates multiple emerging technologies into a single affordable platform.

| Technology | Application |
|---|---|
| Edge AI | Local machine health classification |
| TinyML | Real-time embedded inference |
| Generative AI | Intelligent maintenance assistance |
| NFC | Instant chatbot access |
| Embedded Systems | Sensor acquisition and machine control |
| Additive Manufacturing | Custom mechanical fabrication |
| Laser Cutting | Acrylic enclosure fabrication |
| Predictive Maintenance | Early detection of abnormal behaviour |

The project aims to make intelligent machine monitoring accessible to small-scale industries, educational institutions, and independent manufacturers.

---

## 👨‍💻 Team

**Team 12**

**Hardware Hackathon 4.0**

Project Name: **Edge Drill**

Domain: **Embedded Systems | Edge AI | Industrial Automation | Predictive Maintenance**

---

## 📌 Conclusion

Edge Drill demonstrates the integration of mechanical engineering, embedded systems, TinyML, and Generative AI in a smart drilling platform.

By combining real-time vibration classification, teaching pendant control, and NFC-enabled AI assistance, the project establishes a foundation for affordable predictive maintenance and intelligent manufacturing.

Further hardware testing, multisensor integration, and drilling-cycle validation will support the development of reliable drill bit wear and breakage detection.

---

