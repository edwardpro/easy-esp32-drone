# AGENTS.md

XW-Drone：基于 Arduino 框架的 ESP32 迷你四轴无人机飞控固件。支持 ESP32 / ESP32-S3 / ESP32-C3，IMU 支持 MPU6500 / MPU9250，可通过 SBUS 遥控器、网页遥控器（Web RC）和 MAVLink 地面站三种方式控制。

## 构建与烧录

- 使用 **Arduino IDE 2.3.x 以上**编译（不支持 1.8.19），需安装 esp32 by Espressif Systems 开发板核心。
- 开发板可选 ESP32 Dev Module 或 WeMOS D1 MINI ESP32；C3/S3 通过 `CONFIG_IDF_TARGET_*` 宏自动适配引脚（见 `board_config.h`），无需手动改代码。
- 第三方库依赖：`FlixPeriph`（IMU 驱动）、`SBUS`（遥控器）、`MAVLink`；其余（SPI / WiFi / WebServer / ESPmDNS / Preferences）为 ESP32 核心自带。
- 这是 Arduino 工程：所有 `.ino` 文件在编译时按 Arduino 规则拼接为一个编译单元，函数跨文件直接调用，全局变量通过 `extern` 互相引用，没有常规的 .h/.cpp 声明结构。
- `build/esp32.esp32.esp32/` 是已编译产物（bin/elf/map 等），不要修改。

## 总体入口流程（XW-Drone.ino）

主入口定义全局状态：`t`/`dt`（时间）、`controlRoll/Pitch/Yaw/Throttle/Mode`（摇杆输入，[-1,1]）、`gyro`/`acc`/`rates`（传感器）、`attitude`（姿态四元数）、`landed`。功能开关宏：`WIFI_ENABLED`、`WEB_RC_ENABLED`（均为 1）。

### setup() 初始化顺序

Serial(115200) → disableBrownOut()（关欠压复位）→ setupParameters()（从 NVS 读参数，必须最先）→ setupLED() → setupMotors() → setupWiFi()（默认 AP 模式，SSID `XW_Drone_WiFi`）→ setupWebRC()（HTTP 服务器 :8080）→ setupIMU()（SPI）→ setupRC()（SBUS）。

### loop() 主循环（每帧顺序，由 IMU 数据就绪驱动，约 1kHz）

```
readIMU()                    等待并读取陀螺仪/加速度计，去偏置、旋转到机体系(FLU)
step()                       更新 t / dt / loopRate
readRC()                     读 SBUS 通道 → 归一化写入 control*
readWebRC()                  handleClient() 处理 HTTP；收包时同样写入 control*
processConsoleCommandQueue() 执行网页控制台排队的 CLI 命令（避免阻塞 HTTP 回调）
estimate()                   陀螺积分 + 静止时加速度计重力修正 → attitude
updateBatteryVoltage()       每 0.5s ADC 采样电池电压
control()                    interpretControls → interpretWebRC → failsafe
                             → controlAttitude(角度外环) → controlRates(角速率内环) → controlTorque(电机混控)
sendMotors()                 LEDC PWM 输出到 4 个电机
handleInput()                处理串口 CLI 命令
processMavlink()             发送遥测 / 接收并处理 MAVLink 消息
logData()                    解锁后以 100Hz 记录 10s 环形日志（RAM）
syncParameters()             每秒且电机停转时把改动的参数写回 NVS
updateLED()                  待机常灭 / 解锁慢闪 1Hz / 告警快闪 8Hz
```

### 输入统一路径

三种输入源都写入同一组 `control*` 全局变量和 `controlTime`（最后更新时间，用于失联保护）：
- SBUS（`rc.ino`）：通道校准映射，支持摇杆手势解锁/上锁（油门最低 + 偏航满右/满左）。
- Web RC（`web_rc.ino`）：HTTP POST JSON（t=1 摇杆 / t=2 按钮 / t=4 心跳），死区+灵敏度缩放后写入；按钮解锁/上锁/急停/切模式在 `control.ino` 的 `interpretWebRC()` 做上升沿处理。Web RC 活跃时 SBUS 手势解锁被禁用。
- MAVLink（`mavlink.ino`）：MANUAL_CONTROL 写摇杆；AUTO 模式下 SET_ATTITUDE_TARGET / SET_ACTUATOR_CONTROL_TARGET 可直接写目标姿态/电机。

## 模块说明

### 核心飞行链路

| 文件 | 职责 |
|---|---|
| `XW-Drone.ino` | 主入口，setup/loop 与全局状态定义 |
| `imu.ino` | MPU9250/6500 SPI 驱动（FlixPeriph）；`imuRotation` 安装方向旋转（默认 (0,0,-π/2)）；陀螺零偏自动校准（静止 2s 后）；`ca` 六面加速度计校准 |
| `estimate.ino` | 姿态估计：陀螺低通滤波积分，`landed`（电机停转且 |acc|≈1g）时用加速度计做小权重重力修正 |
| `control.ino` | 串级 PID 飞控。模式 RAW/ACRO/STAB/ALTHOLD/AUTO（默认 STAB，ALTHOLD 为占位未实现）；`armed` 解锁状态；角度外环→角速率内环→X 型四电机混控；推力映射 `motThrMin/Max`；油门 <5% 时怠速、PID 不运行 |
| `motors.ino` | LEDC PWM 电机输出，78kHz / 10bit，MOSFET 直驱（纯占空比）；`pwmMax>=0` 时切 ESC 脉宽模式。电机索引 RL=0, RR=1, FR=2, FL=3 |
| `safety.ino` | 失效保护 `failsafe()`：SBUS 失联自动下降（descend 切 AUTO 模式线性减推力）、Web RC 失联（8s）、摇杆动作可打断 AUTO、倒置 >134° 持续 1.5s 停机、电池三级保护（L1 怠速自动上锁 / L2 仅告警 / L3 锁存自动降落） |
| `battery.ino` | ADC 分压采样（43/33），0.5s 更新 `batteryVoltage`；阈值宏 L1=3.5V L2=3.3V L3=3.0V，<0.5V 视为未接电池 |
| `time.ino` | `step()` 维护 t/dt，统计 loopRate |

### 输入与通信

| 文件 | 职责 |
|---|---|
| `rc.ino` | SBUS 接收（Serial2 / C3 用 Serial1），16 通道；`cr` 交互式通道识别校准；`rcRxPin<0` 禁用 RC |
| `web_rc.ino` | Web 遥控服务端（WebServer :8080）。端点：`GET /`（前端页面）、`POST /web_rc` 与 `/web_rc/heartbeat`（JSON 输入）、`GET /web_rc/status`（电压/摇杆状态）、`GET /console`（增量拉取日志）、`POST /console/cmd`（命令入队）、`/console/enable|disable`。10s 无收包判断连 |
| `web_rc_html.h` | PROGMEM 内嵌的单页前端（HTML/CSS/JS 摇杆界面），前端摇杆输出 ±100、发包 20Hz，值域需与 `web_rc.ino` 的 RAW_MAX/STICK_MAX 保持一致 |
| `wifi.ino` | AP（默认 192.168.4.1）/ STA 模式，UDP :14550 收发；SSID/密码存 NVS，`ap`/`sta` 命令配置后重启生效 |
| `mavlink.ino` | MAVLink over UDP：心跳/姿态/IMU/RC/电机遥测（2Hz/10Hz），参数读写协议，SERIAL_CONTROL 远程 shell（print 输出转发到 GCS），ARM/模式命令，兼容 QGroundControl |

### 支撑设施

| 文件 | 职责 |
|---|---|
| `parameters.ino` | 参数系统：`parameters[]` 表把全局变量指针注册为命名参数（PID、引脚、校准、WiFi 端口、保护超时等），存 NVS 命名空间 "flix"（Preferences）；带变更回调（如改电机引脚自动 setupMotors）；`syncParameters()` 仅在电机停转时写 flash |
| `cli.ino` | 串口/网页/MAVLink 共用的命令行 `doCommand()`：help、p 参数读写、preset 重置、ca/cr 校准、mfr/mfl/mrr/mrl 电机测试（勿装桨）、arm/disarm、模式切换、ps/imu/rc/mot/sys 状态、log dump、reboot/reset。`print()` 同时输出到串口 + MAVLink + 网页控制台 |
| `log.ino` | RAM 环形日志：解锁后 100Hz × 10s，记录姿态/角速率/目标/推力，`log dump` 或 MAVLink LOG_REQUEST_DATA 导出 CSV |
| `led.ino` | 状态 LED（C3 无板载 LED 时编译为空实现）：待机灭、解锁慢闪、低电/失联/倒置快闪 |
| `board_config.h` | 按芯片目标条件编译的引脚表：电机×4、电池 ADC、SBUS 串口/RX、IMU SPI 四线、LED 开关 |

### 数学与工具头文件

| 文件 | 职责 |
|---|---|
| `vector.h` | 3D 向量运算（含 rotationVectorBetween 等） |
| `quaternion.h` | 姿态四元数：fromEuler/toEuler、rotate、rotateVector、fromRotationVector；用 NaN 表示 invalid（跳过对应控制环） |
| `pid.h` | PID 类：积分限幅（windup）、微分低通、dt 异常时清零积分/微分 |
| `lpf.h` | 一阶低通滤波器模板 LowPassFilter<T> |
| `util.h` | mapf、wrapAngle、disableBrownOut、splitString；`Rate`（限频器，`if (rate)` 用法）与 `Delay`（信号持续 N 秒才为真）工具类 |
| `control.h` | 飞行模式枚举与函数声明（仅 WEB_RC_ENABLED 时被 control.ino 引入） |

## 关键约定与注意事项

- **坐标系**：机体系 FLU（前-左-上），偏航右转为负；MAVLink 收发时转换为 FRD/NED（y、z 取反）。
- **NAN 语义**：`controlMode=NAN` 表示无模式通道输入；`attitudeTarget`/`ratesTarget`/`torqueTarget` 置 invalid(NaN) 表示跳过对应控制环（RAW 跳过角度+角速率环，ACRO 跳过角度环）。
- **参数键名 ≤15 字符**（Preferences 限制）；新增参数需加入 `parameters.ino` 的 `parameters[]` 表才能持久化。改 IMU 安装方向参数后需执行 `preset` 重置存储。
- **飞行中不写 flash**（syncParameters 检查 motorsActive），避免控制循环卡顿；同理长耗时命令用 `pause()` 而非 `delay()`，pause 期间维持 step/HTTP/MAVLink 运转。
- **修改需同步前后端**：`web_rc.ino` 的 RAW_MAX/STICK_MAX/死区/灵敏度与 `web_rc_html.h` 前端 JS、`control.ino` 的 TILT_MAX 存在数值耦合。
- 网页命令必须经 `enqueueConsoleCmd` 入队、主循环执行，不要在 HTTP 回调里直接跑耗时命令。
- 电机测试命令会让电机全速运转，调试时不要装桨叶。
- 注释与日志以中文为主，遵循现有风格。