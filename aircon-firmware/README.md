# iPhone 控制大金空调 —— WiFi 红外发射器方案

这台大金空调用的是红外遥控器（照片中的 ARC 系列），而 **iPhone 没有红外发射器**，
无法直接对空调发码。所以整套方案分两部分：

```
iPhone（aircon.html 遥控页面）
   │  WiFi (HTTP)
   ▼
ESP32/ESP8266 + 红外 LED（本目录固件）
   │  红外信号（大金协议）
   ▼
大金空调
```

手机上的页面长得就像照片里那只遥控器：开/关、温度 ▲▼、运转模式、风量、
强力运转、外机静音、离家运转、定时开机/关机/取消，全部对应实现。

## 一、硬件清单（约 15–30 元）

| 元件 | 说明 |
|---|---|
| ESP32 开发板 或 ESP8266（NodeMCU / Wemos D1 mini） | 任选其一，淘宝均有 |
| 红外发射 LED（940nm） | 1–2 只，多只并联可扩大覆盖角度 |
| NPN 三极管 S8050 / 2N2222 | 驱动 LED，增大发射距离 |
| 电阻 470Ω（基极）、可选 33–100Ω（限流） | |
| USB 电源 + 数据线 | 供电即可，功耗极低 |

### 接线（默认使用 GPIO4）

```
GPIO4 ──[470Ω]── 基极
                 S8050/2N2222
5V ──[33Ω]── IR LED(+) ── IR LED(−) ── 集电极
                              发射极 ── GND
```

近距离使用（2–3 米内、对准空调）也可以省掉三极管：
`GPIO4 ──[100Ω]── IR LED(+)，IR LED(−) ── GND`。

装好后把发射器摆在能"看到"空调内机接收窗的位置（如电视柜、对面墙），
接 USB 电源长期供电。

## 二、刷固件

1. 安装 [Arduino IDE](https://www.arduino.cc/en/software)，在开发板管理器中添加
   ESP32 或 ESP8266 支持包。
2. 库管理器中安装 **IRremoteESP8266**（作者 David Conran 等，同时支持 ESP32）。
3. 打开 `daikin_ir_controller.ino`，修改顶部的 WiFi 名称和密码：
   ```cpp
   const char* WIFI_SSID = "你的WiFi名称";
   const char* WIFI_PASS = "你的WiFi密码";
   ```
4. 选择对应开发板与串口，点击上传。
5. 打开串口监视器（115200），能看到分配到的 IP 地址。

## 三、iPhone 上使用

1. iPhone 连接**同一个 WiFi**。
2. Safari 打开 `http://aircon.local`（或串口打印的 IP），就是遥控界面。
3. 点分享按钮 → **添加到主屏幕**，之后就像原生 App 一样全屏使用。

也可以打开仓库 GitHub Pages 上的 `aircon.html`，在右上角 ⚙︎ 设置里填入发射器
地址。注意：https 页面访问局域网 http 设备会被 Safari 拦截（混合内容限制），
所以**推荐直接用发射器自己服务的页面**（固件已内置同一份界面）。

## 四、HTTP API

固件提供简单的 REST 接口（均返回当前状态 JSON，允许跨域）：

| 接口 | 参数 | 说明 |
|---|---|---|
| `GET /api/state` | — | 查询当前状态 |
| `GET /api/set` | `power=on/off` `temp=16..32` `mode=auto/cool/heat/dry/fan` `fan=auto/quiet/1..5` `powerful=0/1` `quiet=0/1` | 设置并立即发码 |
| `GET /api/timer` | `on=分钟` / `off=分钟` / `cancel=1` | 定时开机 / 关机 / 取消 |

例如快捷指令（Shortcuts）里加一条"获取 URL 内容"：
`http://aircon.local/api/set?power=on&mode=cool&temp=25`，
就能用 Siri 喊"打开空调"。

## 五、空调没反应？确认协议型号

固件默认用 `IRDaikinESP`（大金 280bit 协议，覆盖国内常见 ARC433/ARC470 等
家用遥控器）。如果发码后空调不响应：

1. 给 ESP 接一个红外**接收头**（VS1838B，OUT→GPIO14）。
2. 烧录 IRremoteESP8266 自带示例 `IRrecvDumpV2`，用原遥控器对着按几下。
3. 串口会打印识别到的协议名（如 `DAIKIN2`、`DAIKIN216`、`DAIKIN64`）。
4. 在 `.ino` 中把 `IRDaikinESP` 换成对应的类（`IRDaikin2`、`IRDaikin216`…），
   常量前缀相应改为 `kDaikin2Cool` 等，重新烧录即可。

## 六、修改界面

界面源文件是仓库根目录的 `aircon.html`（手机页面与固件内置页面是同一份）。
修改后运行：

```bash
cd aircon-firmware
python3 make_web_ui.py   # 重新生成 web_ui.h
```

再重新编译烧录固件。

## 其它路线（不想焊接？）

- **博联 Broadlink RM4C mini（约 ¥60）**：成品红外发射器，用官方 App 学码
  即可控制，但没有本方案的自定义界面和 API。
- **大金原厂 WiFi 模块（BRP 系列适配器）**：部分机型支持加装，配合大金
  金制家中 App，成本较高。
- **HomeKit**：本固件可进一步接入 [HomeSpan](https://github.com/HomeSpan/HomeSpan)
  或 Homebridge，把空调暴露成 HomeKit 恒温器，用"家庭"App 和 Siri 控制。
