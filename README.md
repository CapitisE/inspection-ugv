# TerraScout

This repository contains the robot description package for the TerraScout mining UGV. The project defines the robot model in URDF and Xacro, including the main chassis, left and right drive wheels, caster wheels, a front camera, a lidar mount, and a gas sensor.


## Project structure
```
├── build/
├── install/
├── log/    
├── src/  
├   └── terra_description/   
├──       └── include/ 
├──       └── src/ 
├──       └── urdf/ 
├──       └── CMakeLists.txt
├──       └── package.xml
├── .gitignore
├── asap-group-4.pptx
└── README.md
```
The key files are located under the package folder:

- `src/terra_description/CMakeLists.txt` builds the package as an ament CMake project.
- `src/terra_description/package.xml` defines the ROS 2 package metadata.
- `src/terra_description/urdf/sam/mine_bot.urdf.xacro` is the main robot model file.
- `src/terra_description/urdf/sam/base/mine_bot_base.xacro` defines the base footprint and body.
- `src/terra_description/urdf/sam/wheels/mine_bot_wheels.xacro` defines the drive wheels and caster wheels.
- `src/terra_description/urdf/sam/sensors/` contains the camera, lidar, and gas sensor modules.
- `src/terra_description/urdf/sam/materials.xacro` defines the robot colors.

## Current robot model

The current URDF includes:

- A rectangular base with a footprint of roughly 0.20 m by 0.15 m.
- Two driven wheels mounted to the left and right sides.
- Two caster wheels for balance and mobility.
- A front camera mount.
- A lidar assembly mounted above the camera area.
- A gas sensor attached near the front of the chassis.

This is a compact mobile robot model rather than a full simulation package.

## Requirements

Before building or running the model, make sure you have:

- Ubuntu Linux
- ROS 2 installed
- `colcon` installed
- `xacro` installed
- `rviz2` installed for visualization

For a standard ROS 2 Jazzy setup, these are usually enough:

```bash
sudo apt update
sudo apt install -y python3-colcon-common-extensions \
  ros-jazzy-xacro \
  ros-jazzy-robot-state-publisher \
  ros-jazzy-joint-state-publisher-gui \
  ros-jazzy-rviz2
```

## Build the package

From the workspace root:

```bash
cd ~/Documents/Projects/Robotics/terrascout
source /opt/ros/jazzy/setup.bash
colcon build --packages-select terra_description --cmake-args -DBUILD_TESTING=OFF
```

Then source the workspace so ROS can see the package:

```bash
source install/setup.bash
```

## Visualize the robot model

There is no custom launch file in this package yet, so the model is easiest to view by running the standard ROS tools directly.

Start the robot state publisher with the Xacro file:

```bash
source /opt/ros/jazzy/setup.bash
source ~/Documents/Projects/Robotics/terrascout/install/setup.bash
ros2 run robot_state_publisher robot_state_publisher --ros-args -p robot_description:="$(xacro ~/Documents/Projects/Robotics/terrascout/src/terra_description/urdf/sam/mine_bot.urdf.xacro)"
```

Open a second terminal and launch the joint state publisher GUI:

```bash
source /opt/ros/jazzy/setup.bash
source ~/Documents/Projects/Robotics/terrascout/install/setup.bash
ros2 run joint_state_publisher_gui joint_state_publisher_gui
```

Open a third terminal and launch RViz:

```bash
rviz2
```

Inside RViz, add a `RobotModel` display. The robot description should load from the `robot_description` parameter published by `robot_state_publisher`.

## Quick test for the URDF

You can also quickly check whether the Xacro file parses correctly:

```bash
source /opt/ros/jazzy/setup.bash
xacro src/terra_description/urdf/sam/mine_bot.urdf.xacro > /tmp/mine_bot.urdf
```

If this command completes without errors, the robot model is valid and the Xacro file is resolving correctly.

## Troubleshooting

### Build fails with `ModuleNotFoundError: No module named 'ament_package'`

This usually means the ROS 2 environment has not been sourced before running `colcon`.

Use:

```bash
source /opt/ros/jazzy/setup.bash
```

Then build again.

### `xacro` is not found

Install it:

```bash
sudo apt install ros-jazzy-xacro
```

### `rviz2` is not found

Install it:

```bash
sudo apt install ros-jazzy-rviz2
```


For now, the main purpose is to define the robot model cleanly and make it easy to visualize in ROS 2 tools.
