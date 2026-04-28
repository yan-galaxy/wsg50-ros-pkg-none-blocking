# WSG-50 夹爪 Script 模式使用说明

## ⚠️ 重要警告（使用前必读）

**在使用 WSG-50 夹爪的 Script 模式之前，必须确保以下两项设置正确，否则将无法正常工作！**

> 🔴 **极其重要：Enable CRC 和 Use text based Interface 设置**
>
> 在 WSG-50 Web 界面的脚本管理页面中，启动 `cmd_measure_fine.lua` 脚本之前，**必须**进行以下两项设置：
>
> 1. ✅ **必须勾选 "Enable CRC"**（启用CRC校验）
>    - 这是通信正常工作的必要条件！
>    - 如果不启用，通信将失败！
>
> 2. ❌ **必须取消勾选 "Use text based Interface"**（禁用基于文本的接口）
>    - 这是 script 模式正常工作的必要条件！
>    - 如果不取消，script 模式将无法正常工作！
>
> **⚠️ 这两项设置是 script 模式能够正常工作的前提条件！如果这两项设置不正确，script 模式将无法正常工作，可能出现通信失败、状态不更新、指令无响应等问题。请务必在启动脚本前仔细检查这两项设置！**

---

## 概述
WSG-50 夹爪支持三种通信模式：polling、script 和 auto_update。本说明文档详细介绍 **script 模式** 的使用方法。

## Script 模式特点
- **非阻塞控制**：可以异步发送位置和速度指令
- **高频状态读取**：支持最高 30 Hz 的状态更新频率
- **实时反馈**：提供位置、速度、力等实时状态信息
- **Topic 控制**：通过 ROS topic 发送控制指令

## 使用步骤

### 1. 准备工作

#### 1.1 在 Web 界面运行脚本文件
在使用 script 模式之前，必须先在 WSG-50 的 Web 界面上运行脚本文件 `cmd_measure_fine.lua`。

**步骤：**
1. 打开浏览器，访问 WSG-50 夹爪的 Web 界面（默认地址：`http://192.168.1.20`）
2. 登录后，进入脚本管理页面
3. 上传或选择脚本文件 `cmd_measure_fine.lua`
4. 启动脚本运行

**重要提示：**
- 脚本文件必须持续运行，否则 script 模式无法正常工作
- 脚本支持自定义命令：0xB0（只读）、0xB1（读取+目标位置和速度）、0xB2（读取+目标速度）
- 测试固件版本：2.6.4

#### 1.2 连接网络
确保您的计算机与 WSG-50 夹爪在同一网络中：
- 夹爪 IP：`192.168.1.20`（默认）
- 端口：`1000`（默认）

### 2. 启动 ROS 驱动节点

#### 2.1 启动命令
```bash
# 基本启动命令（使用默认 IP 192.168.1.20）
roslaunch wsg_50_driver wsg_50_tcp_script.launch

# 指定 IP 地址启动
roslaunch wsg_50_driver wsg_50_tcp_script.launch ip:=192.168.1.20

# 指定 IP 和抓取力限制
roslaunch wsg_50_driver wsg_50_tcp_script.launch ip:=192.168.1.20 force:=80.0
```

#### 2.2 启动参数说明
| 参数 | 默认值 | 说明 |
|------|--------|------|
| `ip` | 192.168.1.20 | 夹爪 IP 地址 |
| `port` | 1000 | 夹爪端口号 |
| `protocol` | tcp | 通信协议（tcp 或 udp） |
| `com_mode` | script | 通信模式 |
| `rate` | 30.0 | 状态更新频率（Hz），最高 30 Hz |
| `force` | 80.0 | 抓取力限制（N） |

#### 2.3 验证启动成功
启动成功后，终端会显示类似以下信息：
```
Connecting to 192.168.1.20:1000 (tcp); communication mode: script ...
Gripper connection stablished
Ready to use. Homing and taring now...
Home position reached.
Setting grasping force limit to 10.0
Init done. Starting timer/thread with target rate 10.0.
```

### 3. 测试位置控制

#### 3.1 发送位置控制指令
使用 `rostopic pub` 命令发送目标位置和速度：

```bash
# 基本语法
rostopic pub /wsg_50_driver/goal_position wsg_50_common/Cmd "mode: ''
pos: 80.0
speed: 20.0" --once
```

**参数说明：**
- `mode`：模式，通常留空即可
- `pos`：目标位置（mm），范围 0.0 - 110.0
- `speed`：移动速度（mm/s），范围 0.1 - 420.0
- `--once`：只发送一次消息后退出（推荐使用）

#### 3.2 测试示例

**示例 1：移动到 80mm 位置**
```bash
rostopic pub /wsg_50_driver/goal_position wsg_50_common/Cmd "mode: ''
pos: 80.0
speed: 20.0" --once
```

**示例 2：闭合到 10mm 位置**
```bash
rostopic pub /wsg_50_driver/goal_position wsg_50_common/Cmd "mode: ''
pos: 10.0
speed: 30.0" --once
```

**示例 3：完全张开到 110mm**
```bash
rostopic pub /wsg_50_driver/goal_position wsg_50_common/Cmd "mode: ''
pos: 110.0
speed: 50.0" --once
```

**示例 4：完全闭合到 0mm**
```bash
rostopic pub /wsg_50_driver/goal_position wsg_50_common/Cmd "mode: ''
pos: 0.0
speed: 20.0" --once
```

### 4. 监控实时状态

#### 4.1 查看夹爪状态
```bash
rostopic echo /wsg_50_driver/status
```

**输出示例：**
```
status: "Target Pos reached"
width: 80.0
speed: 0.0
acc: 0.0
force: 0.0
force_finger0: 0.0
force_finger1: 0.0
---
status: "The Fingers are currently moving"
width: 45.3
speed: 20.1
acc: 0.0
force: 5.2
force_finger0: 2.6
force_finger1: 2.6
---
```

**字段说明：**
- `status`：夹爪状态文本
- `width`：当前开口宽度（mm）
- `speed`：当前速度（mm/s）
- `acc`：加速度
- `force`：电机力（N）
- `force_finger0`：左手指力（N）
- `force_finger1`：右手指力（N）

#### 4.2 查看关节状态
```bash
rostopic echo /joint_states
```

**输出示例：**
```
header: 
  seq: 1234
  stamp: 
    secs: 1641234567
    nsecs: 123456789
  frame_id: "wsg50_base_link"
name: ["wsg50_finger_left_joint", "wsg50_finger_right_joint"]
position: [-0.04, 0.04]
velocity: [0.02, 0.02]
effort: [5.2, 5.2]
---
```

#### 4.3 查看移动状态
```bash
rostopic echo /wsg_50_driver/moving
```

**输出示例：**
```
data: False  # 夹爪静止
---
data: True   # 夹爪正在移动
---
```

### 5. 完整测试流程

#### 5.1 启动驱动（终端 1）
```bash
roslaunch wsg_50_driver wsg_50_tcp_script.launch ip:=192.168.1.20
```

#### 5.2 监控状态（终端 2）
```bash
rostopic echo /wsg_50_driver/status
```

#### 5.3 发送控制指令（终端 3）
```bash
# 张开到 80mm
rostopic pub /wsg_50_driver/goal_position wsg_50_common/Cmd "mode: ''
pos: 80.0
speed: 20.0" --once

# 等待 2 秒
sleep 2

# 闭合到 20mm
rostopic pub /wsg_50_driver/goal_position wsg_50_common/Cmd "mode: ''
pos: 20.0
speed: 30.0" --once

# 等待 2 秒
sleep 2

# 张开到 60mm
rostopic pub /wsg_50_driver/goal_position wsg_50_common/Cmd "mode: ''
pos: 60.0
speed: 25.0" --once
```

### 6. 可用的 ROS 接口

#### 6.1 Topics（话题）

| Topic | 类型 | 方向 | 说明 |
|-------|------|------|------|
| `~/goal_position` | `wsg_50_common/Cmd` | 输入 | 目标位置和速度 |
| `~/goal_speed` | `std_msgs/Float32` | 输入 | 目标速度（仅 script 模式） |
| `~/status` | `wsg_50_common/Status` | 输出 | 夹爪状态信息 |
| `~/moving` | `std_msgs/Bool` | 输出 | 移动状态 |
| `/joint_states` | `sensor_msgs/JointState` | 输出 | 标准关节状态 |

#### 6.2 Services（服务）

| Service | 类型 | 说明 |
|---------|------|------|
| `~/move` | `wsg_50_common/Move` | 移动到指定位置 |
| `~/grasp` | `wsg_50_common/Move` | 抓取（移动并检测物体） |
| `~/release` | `wsg_50_common/Move` | 释放（张开） |
| `~/homing` | `std_srvs/Empty` | 归零 |
| `~/stop` | `std_srvs/Empty` | 停止 |
| `~/move_incrementally` | `wsg_50_common/Incr` | 增量移动 |
| `~/set_acceleration` | `wsg_50_common/Conf` | 设置加速度 |
| `~/set_force` | `wsg_50_common/Conf` | 设置抓取力限制 |
| `~/ack` | `std_srvs/Empty` | 确认故障 |

**注意：** 在 script 模式下，服务调用会阻塞状态更新。

### 7. 常见问题

#### 7.1 🔴 最常见问题：通信失败或状态不更新
**问题：** 启动驱动后出现通信失败、状态不更新、指令无响应等问题。

**🚨 最可能的原因：Enable CRC 和 Use text based Interface 设置不正确！**

**解决方案：**
1. **立即检查 WSG-50 Web 界面的脚本管理页面**
2. **确认 "Enable CRC" 已勾选 ✅**
3. **确认 "Use text based Interface" 已取消勾选 ❌**
4. **重启脚本和 ROS 驱动节点**

**⚠️ 这是 script 模式最常见的问题，90% 的通信问题都是由于这两项设置不正确导致的！**

---

#### 7.2 无法连接到夹爪
**问题：** 终端显示 "Unable to connect, please check the port and address used."

**解决方案：**
1. 检查网络连接：`ping 192.168.1.20`
2. 确认夹爪 IP 地址是否正确
3. 检查防火墙设置
4. **确认 Enable CRC 已勾选，Use text based Interface 已取消勾选**

#### 7.3 状态不更新
**问题：** `rostopic echo /wsg_50_driver/status` 没有输出或输出不更新

**解决方案：**
1. **首先检查：Enable CRC 是否勾选？Use text based Interface 是否取消勾选？**
2. 确认 Web 界面中的 `cmd_measure.lua` 脚本正在运行
3. 检查 `rate` 参数是否设置合理（建议 10-30 Hz）
4. 重新启动驱动节点

#### 7.4 指令无响应
**问题：** 发送位置指令后夹爪没有动作

**解决方案：**
1. **首先检查：Enable CRC 是否勾选？Use text based Interface 是否取消勾选？**
2. 检查 topic 名称是否正确：`rostopic list`
3. 验证消息类型：`rosmsg show wsg_50_common/Cmd`
4. 确认参数范围：位置 0-110mm，速度 0.1-420mm/s

#### 7.5 服务调用阻塞
**问题：** 调用服务后状态停止更新

**说明：** 这是 script 模式的正常行为。服务调用会阻塞夹爪通信，期间不会有状态更新。

**解决方案：**
- 优先使用 topic 控制方式
- 如果必须使用服务，接受状态暂时不更新的情况

### 8. 性能优化建议

#### 8.1 状态更新频率
- **推荐值**：10-20 Hz
- **最大值**：30 Hz（WSG-50 硬件版本 2）
- **设置方法**：修改 launch 文件中的 `rate` 参数

#### 8.2 控制指令频率
- 使用 `--once` 参数避免重复发送
- 给夹爪足够的时间完成移动再发送下一个指令
- 建议间隔至少 0.5 秒

#### 8.3 网络优化
- 使用有线网络连接以提高稳定性
- 避免在网络拥堵时使用高频控制
- 考虑使用 UDP 协议（修改 `protocol` 参数）

### 9. 与其他模式的对比

| 特性 | Polling | Script | Auto_update |
|------|---------|--------|-------------|
| 状态更新频率 | 最高 15 Hz | 最高 30 Hz | 最高 140 Hz |
| Topic 控制 | ❌ | ✅ | ✅ |
| 非阻塞控制 | ❌ | ✅ | ✅ |
| 服务可用 | ✅ | ✅（阻塞） | ❌ |
| FMF 手指力 | ❌ | ✅ | ❌ |
| 推荐场景 | 简单应用 | 平衡性能与功能 | 高速应用 |

### 10. 总结

Script 模式是 WSG-50 夹爪最推荐的通信模式，它提供了：
- ✅ 非阻塞的异步控制
- ✅ 实时状态反馈
- ✅ 灵活的 topic 接口
- ✅ 合理的性能表现

**🔴 关键步骤（按顺序执行）：**

1. **⚠️ 最重要：在 WSG-50 Web 界面中，启动脚本前必须进行两项设置：**
   - ✅ **勾选 "Enable CRC"**
   - ❌ **取消勾选 "Use text based Interface"**
   - **这两项设置不正确，script 模式将无法工作！**

2. Web 界面运行 `cmd_measure.lua` 脚本

3. 启动 ROS 驱动：`roslaunch wsg_50_driver wsg_50_tcp_script.launch ip:=192.168.1.20`

4. 发送控制指令：`rostopic pub /wsg_50_driver/goal_position wsg_50_common/Cmd "mode: '' pos: 80.0 speed: 20.0" --once`

5. 监控状态：`rostopic echo /wsg_50_driver/status`

**⚠️ 再次强调：Enable CRC 和取消 Use text based Interface 是 script 模式正常工作的前提条件！**

按照以上步骤操作，您应该能够成功控制 WSG-50 夹爪并获得实时状态反馈。