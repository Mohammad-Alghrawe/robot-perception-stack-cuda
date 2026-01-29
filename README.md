# 🚀 Robot Perception Stack with CUDA  
### ROS 2 • GPU Acceleration • Jetson • Event-Driven Robotics

A **production-grade robotics perception stack** built with **ROS 2 Humble** and
**CUDA-accelerated depth processing**, designed for **NVIDIA Jetson platforms**.

This project demonstrates how **GPU computing** can be cleanly integrated into a
ROS2 pipeline to drive **real-time perception** and **deterministic robot behavior**
using an **event-driven finite state machine (FSM)**.

---

## ✨ Highlights

- ⚡ **CUDA-accelerated depth perception** (GPU kernel)
- 🤖 **ROS 2 Humble** modular architecture
- 🧠 **Event-driven FSM** (IDLE / MOVE / AVOID)
- 🟢 **Jetson Orin Nano ready**
- 🧩 Clean separation of CPU (ROS2) and GPU (CUDA)
- ▶️ **Single-command bringup** via launch file

---

## 🧠 System Architecture

```text
┌───────────────────────────────┐
│        Depth Camera           │
│   (ASCAMERA HP60C, 16UC1)     │
└───────────────┬───────────────┘
                │
                ▼
┌───────────────────────────────┐
│     ROS 2 Image Topic         │
│  /depth0/image_raw (16UC1)    │
└───────────────┬───────────────┘
                │
                ▼
┌───────────────────────────────┐
│   CUDA Perception Node        │
│   ─ GPU Reduction Kernel      │
│   ─ Min Depth Computation     │
│   ─ mm → meters               │
└───────────────┬───────────────┘
                │
                ▼
┌───────────────────────────────┐
│   Event Topic                 │
│   /obstacle_detected (Bool)   │
└───────────────┬───────────────┘
                │
                ▼
┌───────────────────────────────┐
│   FSM Node (ROS2)             │
│   IDLE → MOVE → AVOID         │
│   Event-Driven Transitions    │
└───────────────────────────────┘
Repository Structure

robot-perception-stack-cuda/
├── perception_cuda/
│   ├── src/
│   │   ├── perception_node.cpp   # ROS2 CPU logic
│   │   ├── depth_cuda.cu          # CUDA kernels
│   │   └── depth_cuda.cuh         # CUDA interfaces
│   └── CMakeLists.txt
│
├── fsm_node/
│   └── src/fsm_node.cpp           # Event-driven FSM
│
├── robot_perception_bringup/
│   └── launch/
│       └── perception_stack.launch.py
│
└── README.md

▶️ One-Command Bringup

cd ~/robot_ws
source install/setup.bash
ros2 launch robot_perception_bringup perception_stack.launch.py

This command launches:

Depth camera driver
CUDA perception node
FSM behavior node


⚡ CUDA Perception Details
Input: sensor_msgs/Image (encoding: 16UC1)
Processing:
GPU kernel computes minimum non-zero depth
Data processed in millimeters
Converted to meters
Threshold:
Obstacle detected if < 0.6 m
Output :/obstacle_detected  (std_msgs/Bool)

🤖 Finite State Machine (FSM):
State	Description
IDLE	System startup
MOVE	Path is clear
AVOID	Obstacle detected

Transitions are fully event-driven based on GPU perception output.

🧪 Tested Environment :

NVIDIA Jetson Orin Nano

🐧 Ubuntu 22.04 (aarch64)
🤖 ROS 2 Humble
⚡ CUDA 12.x
📷 ASCAMERA HP60C Depth Camera

🎯 Why This Project?

This project showcases:
Real-time GPU computing in robotics
Clean ROS2 system design
Production-style deployment on embedded hardware
Event-driven robot behavior
It is designed to reflect real-world robotics engineering practices rather than
toy examples.

🏷️ Tags:#ROS2 #CUDA #Jetson #Robotics #GPUComputing #Perception #FSM














