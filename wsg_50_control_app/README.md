# wsg_50_control_app

WSG 50夹爪的上层位置控制应用包，用于实现各种运动控制算法。

## 功能包结构

```
wsg_50_control_app/
├── CMakeLists.txt
├── package.xml
├── launch/
│   ├── sine_motion.launch
│   └── linear_motion.launch
└── src/
    ├── sine_motion_node.cpp
    └── linear_motion_node.cpp
```

## 节点说明

### sine_motion_node

实现WSG 50夹爪的正弦运动控制。该节点会持续向`/wsg_50_driver/goal_position`话题发布位置命令，实现周期性的正弦运动。

**特点**：
- 速度根据位置对时间的导数计算，是真实的物理量（mm/s）
- 速度范围限制在5-400mm/s之间，超出范围会被钳制
- 在正弦运动的转折点（峰值/谷值），速度为0（理论值，实际被钳制到最小速度5mm/s）
- 在正弦运动的中间点（过零点），速度达到最大值

#### 订阅的话题

无

#### 发布的话题

- `/wsg_50_driver/goal_position` (wsg_50_common/Cmd): 目标位置命令

#### 参数

- `~amplitude` (double, default: 5.0): 正弦运动的振幅（mm）
- `~frequency` (double, default: 30.0): 正弦运动的频率（Hz）
- `~offset` (double, default: 10.0): 正弦运动的偏移量（mm）
- `~rate` (double, default: 30.0): 控制循环频率（Hz）
- **注意**: 速度是动态计算的，范围固定为5-400mm/s

### linear_motion_node

实现WSG 50夹爪的直线往返运动控制。该节点会持续向`/wsg_50_driver/goal_position`话题发布位置命令，在最小位置和最大位置之间往返运动。

**特点**：
- 简单的直线往返运动，在两个端点之间切换
- 恒定速度运动，速度可配置
- 适合测试夹爪的基本开合功能

#### 订阅的话题

无

#### 发布的话题

- `/wsg_50_driver/goal_position` (wsg_50_common/Cmd): 目标位置命令

#### 参数

- `~min_position` (double, default: 0.0): 最小位置（mm）
- `~max_position` (double, default: 20.0): 最大位置（mm）
- `~speed` (double, default: 200.0): 运动速度（mm/s）
- `~rate` (double, default: 10.0): 控制循环频率（Hz）

## 使用方法

### 1. 编译功能包

```bash
cd /home/galaxy/Desktop/wsg50_ws
catkin_make
source devel/setup.bash
```

### 2. 启动节点

#### 使用launch文件启动（推荐）

```bash
roslaunch wsg_50_control_app sine_motion.launch
```

#### 直接运行节点

```bash
rosrun wsg_50_control_app sine_motion_node
```

#### 自定义参数启动

```bash
rosrun wsg_50_control_app sine_motion_node _amplitude:=3.0 _frequency:=1.0 _offset:=8.0
```

#### 启动直线往返运动节点

```bash
roslaunch wsg_50_control_app linear_motion.launch
```

或直接运行：

```bash
rosrun wsg_50_control_app linear_motion_node
```

自定义参数：

```bash
rosrun wsg_50_control_app linear_motion_node _min_position:=5.0 _max_position:=30.0 _speed:=300.0
```

### 3. 手动测试位置控制

你也可以手动发布位置命令来测试：

```bash
rostopic pub /wsg_50_driver/goal_position wsg_50_common/Cmd "mode: '' 
pos: 10.0 
speed: 400.0" --once
```

## 正弦运动公式

位置计算公式：
```
position(t) = offset + amplitude * sin(2π * frequency * t)
```

速度计算公式（位置对时间的导数）：
```
speed(t) = |d(position)/dt| = |amplitude * 2π * frequency * cos(2π * frequency * t)|
```

实际使用的速度（钳制到安全范围）：
```
actual_speed(t) = clamp(speed(t), 5.0, 400.0)
```

## 直线往返运动

直线往返运动在最小位置和最大位置之间进行简单的往返切换。

运动特点：
- 在最小位置和最大位置之间切换
- 恒定速度运动
- 适合测试夹爪的基本开合功能

运动周期：
```
T = 2 * (max_position - min_position) / speed
```

其中：
- `T`: 一个完整往返周期的时间（秒）
- `max_position`: 最大位置（mm）
- `min_position`: 最小位置（mm）
- `speed`: 运动速度（mm/s）

**示例计算**：
- 如果 min_position=0mm, max_position=20mm, speed=200mm/s
- 单程时间 = (20 - 0) / 200 = 0.1秒
- 往返周期 = 2 * 0.1 = 0.2秒

## 正弦运动详细说明

其中：
- `t`: 时间（秒）
- `position(t)`: t时刻的目标位置（mm）
- `speed(t)`: t时刻的理论速度（mm/s），通过位置对时间求导得到
- `actual_speed(t)`: t时刻的实际使用速度（mm/s），钳制在5-400mm/s范围内
- `offset`: 偏移量，决定运动的中心位置
- `amplitude`: 振幅，决定运动的幅度（mm）
- `frequency`: 频率，决定运动的快慢（Hz）

**速度变化规律**：
- 速度是位置对时间的导数，是真实的物理量
- 在正弦波的峰值和谷值（转折点），理论速度为0，实际被钳制到最小速度5mm/s
- 在正弦波过零点（中间位置），速度达到最大值：`v_max = amplitude * 2π * frequency`
- 速度随位置平滑变化，反映真实的运动特性

**示例计算**：
- 如果 amplitude=5mm, frequency=30Hz
- 最大速度 = 5 * 2π * 30 ≈ 942 mm/s
- 由于超过400mm/s限制，实际最大速度会被钳制到400mm/s

## 示例配置

### 正弦运动配置

#### 缓慢小幅运动
```xml
<param name="amplitude" value="2.0" />
<param name="frequency" value="0.2" />
<param name="offset" value="10.0" />
```

#### 快速大幅运动
```xml
<param name="amplitude" value="8.0" />
<param name="frequency" value="1.0" />
<param name="offset" value="10.0" />
```

### 直线往返运动配置

#### 小范围快速往返
```xml
<param name="min_position" value="0.0" />
<param name="max_position" value="10.0" />
<param name="speed" value="300.0" />
```

#### 大范围慢速往返
```xml
<param name="min_position" value="5.0" />
<param name="max_position" value="50.0" />
<param name="speed" value="100.0" />
```

## 依赖

- `roscpp`: ROS C++客户端库
- `std_msgs`: 标准消息类型
- `wsg_50_common`: WSG 50夹爪通用消息定义

## 注意事项

1. 确保WSG 50驱动节点正在运行
2. 位置范围通常为0-110mm，请根据实际情况调整参数
3. 速度设置不宜过大，以免损坏设备
4. 建议先使用较小的振幅和频率进行测试

## 作者

galaxy

## 许可证

BSD