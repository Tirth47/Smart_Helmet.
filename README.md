
<div align="center">

# 🪖 Smart Helmet

### IoT-Based Accident Detection & Emergency Alert System

**Smart Detection | Automated Alerts | Enhanced Rider Safety**

🏆 **National-Level Hackathon Winner — Ganpat University**

![IoT](https://img.shields.io/badge/IoT-Smart_Helmet-blue?style=for-the-badge)
![ESP8266](https://img.shields.io/badge/ESP8266-NodeMCU-red?style=for-the-badge)
![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Python](https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white)
![FastAPI](https://img.shields.io/badge/FastAPI-009688?style=for-the-badge&logo=fastapi&logoColor=white)
![React Native](https://img.shields.io/badge/React_Native-20232A?style=for-the-badge&logo=react&logoColor=61DAFB)
![Firebase](https://img.shields.io/badge/Firebase-FFCA28?style=for-the-badge&logo=firebase&logoColor=black)

</div>

---

## 📌 Project Overview

Smart Helmet is an innovative IoT-based road safety system designed to detect potential motorcycle accidents and automatically notify emergency contacts with the rider's location.

The system integrates embedded hardware, motion sensors, a Python-based backend and a mobile application to provide an automated emergency communication solution.

This project was developed collaboratively during a national-level hackathon at Ganpat University, where our team secured a winning position.

---

## 🎯 Problem Statement

Delayed emergency response after road accidents can significantly increase the risk of serious injuries.

Traditional helmets provide physical protection but lack intelligent accident detection and emergency communication capabilities.

Smart Helmet aims to address this problem by integrating IoT technology with automated emergency alerts and location sharing.

---

## ✨ Key Features

- 🚨 Automatic accident detection using MPU6050.
- 📡 ESP8266-based wireless communication.
- 📍 Smartphone GPS location sharing.
- 📧 Automated emergency email notifications.
- ⏳ Emergency alert cancellation mechanism.
- 🔘 Physical push-button cancellation.
- 💡 LED-based accident warning.
- 👥 Emergency contact management.
- 📱 React Native mobile application.
- 🔐 Firebase-based user authentication.
- 🌐 FastAPI backend integration.
- 🗺️ Google Maps location links in emergency alerts.

---

## 🏗️ System Architecture

```mermaid
flowchart TD
    A[MPU6050 Motion Sensor] --> B[ESP8266 NodeMCU]
    C[React Native Mobile App] --> D[GPS Location]
    C --> E[Emergency Contacts]
    C --> F[Firebase]

    D --> B
    E --> B

    B --> G{Abnormal Movement Detected?}
    G -->|No| A
    G -->|Yes| H[LED Warning]

    H --> I{Button Pressed?}
    I -->|Yes| J[Cancel Alert]
    J --> A

    I -->|No| K[FastAPI Backend]
    K --> L[Gmail SMTP Service]
    L --> M[Emergency Contacts]
    M --> N[Google Maps Location]
```

---

## ⚙️ How It Works

1. The MPU6050 sensor continuously monitors the rider's movement.
2. The ESP8266 processes acceleration data.
3. When acceleration exceeds the configured demo threshold of 2.0 G, a potential accident is detected.
4. The LED activates to warn the rider.
5. The rider can cancel the emergency alert using a physical push button.
6. If the alert is not cancelled, the ESP8266 sends an HTTP request to the FastAPI backend.
7. The backend attempts to send an emergency email to the registered emergency contacts.
8. The email includes the rider's last shared location through a Google Maps link.

---

## 🛠️ Technology Stack

| Category | Technology |
|----------|------------|
| Microcontroller | ESP8266 NodeMCU |
| Motion Sensor | MPU6050 |
| Firmware | Arduino C++ |
| Backend | Python, FastAPI |
| Mobile Application | React Native, Expo |
| Authentication | Firebase Authentication |
| Database | Firebase Realtime Database |
| Email Service | Gmail SMTP |
| Communication | Wi-Fi, HTTP, REST API |
| Location Services | Smartphone GPS |
| Development Tools | Arduino IDE, VS Code |
| Version Control | Git & GitHub |

---

## 🔧 Hardware Components

| Component | Purpose |
|-----------|---------|
| ESP8266 NodeMCU | Processing and wireless communication |
| MPU6050 | Motion and acceleration detection |
| LED | Visual accident warning |
| Push Button | Emergency alert cancellation |
| Resistor | LED current protection |
| Jumper Wires | Circuit connections |
| Power Supply | Powering the hardware |
| Helmet | Hardware mounting platform |

---

## 🔌 Hardware Wiring

| Component | ESP8266 Pin |
|-----------|-------------|
| MPU6050 SDA | D2 |
| MPU6050 SCL | D1 |
| MPU6050 VCC | 3.3V |
| MPU6050 GND | GND |
| Push Button | D5 |
| LED | D7 |

The push button uses the `INPUT_PULLUP` configuration.

---

## 📂 Project Structure

```text
Smart_Helmet/
│
├── ESP_codes/
│   ├── main.ino
│   └── Other experimental Arduino sketches
│
├── smart-helmet-backend/
│   ├── main.py
│   └── requirements.txt
│
├── smart-helmet-app/
│   ├── assets/
│   ├── src/
│   ├── App.js
│   ├── firebase.js
│   └── package.json
│
├── .gitignore
└── README.md
```

---

## 🚀 Installation & Setup

### Prerequisites

- Arduino IDE
- ESP8266 board support
- Python 3.10+
- Node.js 18+
- Firebase project
- Expo development environment
- Gmail App Password
- Wi-Fi network

---

### 1. Clone the Repository

```bash
git clone https://github.com/Tirth47/Smart_Helmet.git
cd Smart_Helmet
```

---

### 2. ESP8266 Firmware Setup

Open the following file in Arduino IDE:

```text
ESP_codes/main.ino
```

Install the required libraries:

- ESP8266WiFi
- ESP8266HTTPClient
- ESP8266WebServer
- Wire
- MPU6050

Select the board:

```text
NodeMCU 1.0 (ESP-12E Module)
```

Configure your Wi-Fi credentials:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

Configure the backend URL:

```cpp
String url = "http://YOUR_BACKEND_IP:8000/send-email";
```

Upload the firmware to ESP8266.

Open Serial Monitor at 115200 baud to obtain the ESP8266 IP address.

---

### 3. Backend Setup

Navigate to the backend directory:

```bash
cd smart-helmet-backend
```

Create a Python virtual environment:

```bash
python -m venv .venv
```

Activate the environment on Windows:

```powershell
.\.venv\Scripts\Activate.ps1
```

Install dependencies:

```bash
pip install -r requirements.txt
```

Create a `.env` file inside the backend folder:

```env
EMAIL_USER=your_email@gmail.com
EMAIL_PASS=your_gmail_app_password
```

Start the backend server:

```bash
uvicorn main:app --host 0.0.0.0 --port 8000 --reload
```

API documentation:

```text
http://localhost:8000/docs
```

---

### 4. Mobile Application Setup

Open a new terminal from the project root:

```bash
cd smart-helmet-app
npm install
```

Configure Firebase credentials in:

```text
firebase.js
```

Configure the ESP8266 IP address in:

```text
src/services/espService.js
```

Start the Expo application:

```bash
npm run start
```

Scan the QR code using a compatible Expo Go version or development build.

---

## 🌐 Network Configuration

The following devices must be connected to the same accessible local network:

- ESP8266 Smart Helmet
- Smartphone running the mobile application
- Computer running the FastAPI backend

Ensure that the mobile application uses the correct ESP8266 IP address and the firmware uses the correct backend LAN IP address.

---

## 🔗 API Endpoints

| Method | Endpoint | Description |
|--------|----------|-------------|
| POST | `/send-email` | Send emergency email notifications |
| GET | `/docs` | FastAPI documentation |
| GET | `/location` | ESP8266 location and contact synchronization |

---

## 📸 Project Showcase

<!--
Upload your project images to a screenshots folder
and uncomment the following sections.

### Hardware Prototype

![Smart Helmet Hardware](screenshots/hardware.jpg)

### Circuit Integration

![Circuit](screenshots/circuit.jpg)

### Mobile Application

![Mobile App](screenshots/mobile-app.png)

### Emergency Email Alert

![Email Alert](screenshots/email-alert.png)

### Hackathon Achievement

![Hackathon Winner](screenshots/hackathon.jpg)
-->

---

## 🏆 Hackathon Achievement

### National-Level Hackathon Winner

**Ganpat University**

Our Smart Helmet project secured a winning position at a national-level hackathon by presenting an innovative IoT-based road safety solution.

The project demonstrates practical knowledge of:

- Embedded systems
- Internet of Things
- Hardware-software integration
- Sensor data processing
- Backend API development
- Wireless communication
- Automated emergency notification systems

---

## 💡 Real-World Applications

- Motorcycle rider safety
- Delivery personnel safety
- Intelligent transportation systems
- Connected vehicle safety solutions
- Automated emergency communication
- IoT-based accident detection research

---

## 🔮 Future Enhancements

- Dedicated GPS and GSM modules
- Automatic SMS notifications
- Machine learning-based accident detection
- Real-time location tracking
- Helmet-wearing detection
- Battery monitoring
- Secure cloud backend deployment
- Improved accident detection accuracy
- Emergency service integration

---

## 🔒 Security & Privacy

- Store sensitive credentials in environment variables.
- Never upload Wi-Fi passwords or email credentials.
- Configure secure Firebase database rules.
- Protect user location and emergency contact information.
- Implement API authentication before public deployment.
- Use encrypted communication in production.

---

## ⚠️ Disclaimer

This project is an educational and hackathon prototype.

The current 2.0 G-force accident detection threshold is intended for demonstration purposes and requires further testing before real-world use.

Emergency alert delivery depends on network connectivity, location availability and email service availability.

This system is not a certified safety device and should not replace professional emergency services.

---

## 👥 Team Contributions

This project was developed collaboratively during a national-level hackathon.

The project includes contributions across:

- ESP8266 firmware development
- Hardware design and sensor integration
- Python backend development
- REST API integration
- Mobile application development
- Firebase integration
- System testing and demonstration

The original team members retain credit for their respective contributions.

---

## 👨‍💻 About Me

### Tirth Patel 

**Computer Engineering Student | Full-Stack & IoT Enthusiast**

- 🎓 B.Tech in Computer Engineering
- 🏫 U.V. Patel College of Engineering
- 🏛️ Ganpat University
- 📚 Third Year Computer Engineering
- 🏆 National-Level Hackathon Winner

Passionate about software development, embedded systems, artificial intelligence and building innovative solutions for real-world problems.

[![GitHub](https://img.shields.io/badge/GitHub-Tirth47-181717?style=for-the-badge&logo=github)](https://github.com/Tirth47)

[![LinkedIn](https://img.shields.io/badge/LinkedIn-Tirth_Patel-0077B5?style=for-the-badge&logo=linkedin)](https://www.linkedin.com/in/tirth-patel-33a4a7326/)

[![Email](https://img.shields.io/badge/Email-Contact_Me-EA4335?style=for-the-badge&logo=gmail&logoColor=white)](mailto:tirthpatel4703@gmail.com)

---

<div align="center">

### ⭐ If you find this project useful, consider giving it a star!

**Developed with ❤️ by Team Smart Helmet**

**Innovating Today for a Safer Tomorrow**

</div>
