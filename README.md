# Vehicle Cruise Control & Adaptive Cruise Control Simulation  
### C Backend + HTML/CSS/JS Frontend + Realistic Physics Engine

This project simulates a realistic **Vehicle Cruise Control System** (CC) and **Adaptive Cruise Control System** (ACC) using:

- **C** for backend physics simulation  
- **HTML, CSS, JavaScript** for the dashboard UI  
- **Realistic engine torque curve**  
- **Gearbox & driveline model**  
- **Aerodynamic drag & rolling resistance**  
- **Speedometer & tachometer with animated needles**  
- **Throttle %, RPM, Gear, ACC status, Target speed neon display**  

---

# 🚀 Features

### ✔ Cruise Control (Set / Increase / Decrease / Brake)  
### ✔ Adaptive Cruise Control (maintains distance to lead car)  
### ✔ Engine Torque Curve (N·m vs RPM)  
### ✔ Gearbox (1–5) with final drive  
### ✔ Aerodynamic drag + rolling resistance  
### ✔ Smooth throttle control  
### ✔ RPM limiter (7500 RPM)  
### ✔ Fully animated vehicle dashboard  
### ✔ Neon-glow UI for target speed  
### ✔ Real-time telemetry (throttle, rpm, gear)

---

# 📂 Project Structure

vehicle-cruise-control/
│
├── backend/
│ ├── include/
│ │ └── cruise.h
│ ├── src/
│ │ ├── cruise.c
│ │ └── server.c
│ ├── build/
│ │ └── cruise.exe (generated after compilation)
│ └── README.md
│
├── frontend/
│ ├── css/
│ │ └── style.css
│ ├── img/
│ │ ├── speed-dial.png
│ │ ├── rpm-dial.png
│ │ └── album.png
│ ├── js/
│ │ └── app.js
│ └── index.html
│
└── README.md (this file)

yaml
Copy code

---

# 🛠 Installation & Running the Project

## **Step 1 — Install Dependencies**
You must have:

- **GCC** (MinGW for Windows)
- **VS Code** or any code editor
- **Web Browser** (Chrome recommended)

---

## **Step 2 — Build the Backend**

Open terminal in:

backend/

bash
Copy code

Run:

gcc src/server.c src/cruise.c -Iinclude -o build/cruise.exe -lws2_32
If successful, you will get:

bash
Copy code
build/cruise.exe
Step 3 — Start the Backend Server
Run:

sh
Copy code
build/cruise.exe
You should see:

arduino
Copy code
Server running at http://localhost:8000
Keep this window open.

Step 4 — Start the Frontend
Open the file:

bash
Copy code
frontend/index.html
Open it in Chrome.

You will see the full dashboard with:

Speedometer

RPM dial

Gear indicator

Neon target speed

Throttle %, RPM info

ACC / CC controls

