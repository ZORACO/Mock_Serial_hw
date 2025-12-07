# Mock Serial Hardware Interface (ROS2)

This package implements a mock ROS2 hardware interface using `ros2_control`.  
It simulates a single joint connected over a serial-like interface and allows testing controllers, URDF, and hardware plugins without real hardware.

---

## 🚀 Features
- Custom hardware interface: `MockSerialSystem`
- Single joint robot (URDF/Xacro)
- Position control using `ros2_control`
- Launch file for quick testing
- RViz visualization support

---

## 📦 Package Structure
mock_serial_hw/
├── CMakeLists.txt
├── package.xml
├── include/mock_serial_hw/
│ └── mock_serial_system.hpp
├── src/
│ └── mock_serial_system.cpp
├── urdf/
│ └── single_joint_robot.xacro
├── config/
│ └── controller.yaml
├── launch/
│ └── mock_serial_hw.launch.py
└── README.md



---

## 🛠 Prerequisites
- ROS2 Humble or Jazzy  
- Ubuntu 22.04 / 24.04  
- colcon build tools  
- C++17 support  

---

## 🔧 Build Instructions

Open terminal:

```bash
cd ~/ros2_ws
colcon build --packages-select mock_serial_hw --symlink-install
source ~/ros2_ws/install/setup.bash
ros2 launch mock_serial_hw mock_serial_hw.launch.py

```
Add Robot 
Set Positions


