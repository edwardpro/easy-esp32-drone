# XW-Drone — ESP32 迷你无人机飞控固件

**中文** | [English](README.en.md)

基于 Arduino 框架的 ESP32 迷你四轴无人机飞控，支持 SBUS 遥控器、网页遥控器和 MAVLink 地面站。

## 项目来源与许可

- 本工程来自 **ESP32 迷你无人机套件资料中的 XW-Drone 源代码**。
- 原有说明标注适配 **琛光 E1 系列无人机**，配套硬件工程发布于[嘉立创开源硬件平台](https://oshwhub.com/songge8/project_qqqyfdkm)。
- 当前资料未明确提供软件上游仓库地址；上述链接是硬件工程链接，并非软件仓库。
- 本目录的 [LICENSE](LICENSE) 包含 **GNU GPL v3** 和 **Commons Clause v1.0** 附加条件，许可方标注为 **琛光 / ChenGuang**。销售软件或包含该软件的硬件产品等商业行为需事先取得书面授权，具体以许可文件为准。

## 主要功能

- **硬件适配**：ESP32 / ESP32-S3 / ESP32-C3；MPU6500 / MPU9250 SPI 姿态传感器。引脚按芯片目标自动选择，见 `board_config.h`。
- **姿态与控制**：四元数姿态估计、陀螺仪零偏校准、六面加速度计校准、角度/角速率串级 PID、X 型四电机混控。
- **飞行模式**：RAW、ACRO、STAB（默认）及 AUTO。AUTO 用于外部目标控制和自动下降；ALTHOLD 仅为占位，尚未实现定高，也不提供自主导航。
- **三种控制入口**：SBUS、内嵌网页摇杆（约 20 Hz）和 MAVLink over UDP，可配合 QGroundControl 使用。
- **Wi-Fi**：AP / STA 模式，默认 AP 提供自动跳转门户；网页支持状态查看、解锁/上锁、急停及调试控制台。
- **安全保护**：输入失联保护、倒置停机、分级低电压告警/禁止解锁/自动下降和状态 LED（C3 默认禁用 LED）。自动下降是减推力策略，并非基于高度传感器的精准降落。
- **参数与调试**：NVS 参数持久化、串口/网页/MAVLink 共用 CLI、遥测和 RAM 飞行日志；电机停转时才同步参数到 flash。

## 硬件与编译需求

| 项目 | 要求 |
| --- | --- |
| 硬件 | ESP32、ESP32-S3 或 ESP32-C3 飞控板，MPU6500/9250，匹配的四电机驱动与电池采样电路 |
| IDE | **Arduino IDE 2.3.x 或以上**，不支持 Arduino IDE 1.8.19 |
| 开发板核心 | 开发板管理器中的 **esp32 by Espressif Systems**，使用 **3.x** API；现有构建记录为 **3.3.8** |
| 第三方库 | **FlixPeriph**、**SBUS**、**MAVLink**（见下方兼容性说明） |
| 内置库 | SPI、WiFi、WiFiUDP、WebServer、DNSServer、ESPmDNS、Preferences，由 ESP32 核心提供 |
| 连接 | 支持数据传输的 USB 线；按开发板需要安装 USB 转串口驱动 |

第三方库需要提供 `FlixPeriph.h`、`SBUS.h`、`MAVLink.h`。本项目使用 `MPU9250(SPI, cs)`、`SBUS(serial)`、`SBUSData` 等接口；名称相同的其他库未必兼容。优先使用套件配套的依赖；库管理器中没有兼容库时，通过“项目 → 加载库 → 添加 .ZIP 库”安装，或将库放入 Arduino sketchbook 的 `libraries/` 目录。当前目录未附带依赖源码或版本锁定文件。

> `motors.ino` 使用 ESP32 核心 3.x 的 `ledcAttach`、`ledcChangeFrequency` 等 API，旧版 2.x 核心不能直接编译。

## 编译与烧录方法

1. 安装 Arduino IDE，在“首选项 → 附加开发板管理器网址”加入：
   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
2. 打开开发板管理器，安装 **esp32 by Espressif Systems**；建议先使用现有构建记录中的 **3.3.8**，再安装上述三个第三方库。
3. 打开本目录的 **`XW-Drone.ino`**。保持文件夹名为 **`XW-Drone`**，所有 `.ino` / `.h` 文件均留在该目录。Arduino 会把各 `.ino` 文件拼接编译，不要只复制主文件。
4. 根据芯片选择开发板：
   - ESP32：**ESP32 Dev Module** 或 **WeMOS D1 MINI ESP32**。
   - ESP32-C3：对应的 C3 开发板，例如 **ESP32C3 Dev Module**。
   - ESP32-S3：对应的 S3 开发板，例如 **ESP32S3 Dev Module**。
   - Flash 容量、PSRAM、USB 和分区设置应匹配实际硬件；不要将 ESP32 的配置直接套用到 C3/S3。
5. 核对 `board_config.h` 的电机、IMU SPI、SBUS 和电池 ADC 引脚与实际接线一致。默认电机输出为 **MOSFET 直驱、78 kHz、10 bit PWM**；使用 ESC 时需按 `motors.ino` 的说明调整频率与脉宽参数。
6. 点击“验证”编译，确认无报错；连接开发板、选择串口后点击“上传”。若无法进入下载模式，按开发板说明操作 BOOT / RESET。
7. 打开串口监视器，选择 **115200 baud** 和换行结束符，检查初始化信息。

`build/esp32.esp32.esp32/` 为现有 ESP32 编译产物，不是源码，也不适用于所有板型；建议按实际硬件重新编译，不要修改该目录。

### 常见编译问题

- **找不到头文件**：检查第三方库是否安装到当前 IDE 的 sketchbook，并确认头文件名称正确。
- **SBUS / MPU9250 接口报错**：检查是否装了不兼容的同名库，换用匹配上述接口的配套版本。
- **`ledcAttach` 未声明**：检查 ESP32 核心是否为 3.x，以及是否选中了正确的 ESP32 系列开发板。
- **程序空间不足**：在硬件允许的前提下选择应用空间更大的分区，并重新编译。

## 首次使用

1. **先拆下所有桨叶**，确认电机顺序、方向及传感器安装方向，通电后保持静止以完成陀螺仪零偏校准。
2. 连接默认 Wi-Fi：
   - SSID：`XW_Drone_WiFi`
   - 密码：`12345678`
   - 网页遥控器：<http://192.168.4.1:8080/>（未自动弹出时手动打开）。
   - 以上是默认 AP 设置；NVS 中已保存的设置优先，STA 模式使用实际分配的 IP。
3. 在串口或网页调试控制台输入 `help` 查看命令，使用 `imu`、`ps`、`rc`、`mot`、`wifi` 检查状态；按需执行 `ca` 六面校准、`cr` SBUS 校准。
4. MAVLink 默认使用 UDP **14550** 端口；将地面站连接到同一网络后配置 UDP 连接。
5. 更换硬件或 IMU 安装方向后，重新核对参数并校准。`preset` 会重置参数存储，不是保存命令；使用前先记录自己的配置。

> **安全提示：** `mfr` / `mfl` / `mrr` / `mrl` 电机测试命令会让对应电机全速运转。校准、调试和电机测试时务必拆桨。首次飞行前验证失联保护、电压读数和电机方向；本项目不应被视为经过认证的飞行安全系统。

## 代码结构

| 文件 | 职责 |
| --- | --- |
| `XW-Drone.ino` | 初始化和主循环 |
| `board_config.h` | 各芯片的默认引脚配置 |
| `imu.ino` / `estimate.ino` | IMU 驱动、校准与姿态估计 |
| `control.ino` / `motors.ino` | PID、混控与电机 PWM |
| `safety.ino` / `battery.ino` | 失效与电池保护 |
| `rc.ino` / `web_rc.ino` / `web_rc_html.h` | SBUS 与网页遥控 |
| `wifi.ino` / `mavlink.ino` | Wi-Fi、门户与 MAVLink 通信 |
| `parameters.ino` / `cli.ino` / `log.ino` | 参数、控制台与日志 |

# 更新日志

## 20260515
* 优化电压检测精度
* 更合理的低电保护阈值

## 20260430
* 优化电量报警逻辑，低电禁止解锁、自动上锁、自动降落
* 油门推力控制逻辑优化，增加油门推力上下限参数MOT_THR_MIN和MOT_THR_MAX
* 优化网页遥控界面

## 20260428
* 适配EPS32-C3、ESP32-S3

## 20260417
* 修复调试日志显示不全的BUG，并优化提示命令显示

## 20260416
* 降低遥控器调试常规日志的打印频率
* 服务端无法准确的监控网络信号质量，前端已经准确实现，清理服务端的网络监控

## 20260415
* 增加LED状态提示，开发板状态LED解锁慢闪，低电、失联等警告状态快闪
* 电机引脚参数化，可通过调试控制台设置
* WIFI用户名密码参数化，可通过调试控制台设置
* 修复网络延迟计算逻辑错误
* 适当提高网页遥控发包频率到20Hz,为了不影响性能，建议不要超过20Hz
* 更新一些常规功能

## 20260328
* 重构WEB遥控器底层逻辑
* 清理WEB遥控器服务端冗余

## 20260327
* 大幅优化WEB遥控器
* 添加web遥控器调试功能
* 增加倒置保护，飞机长时间倒置判定为异常，停机避免损失扩大
