/*
 * 大金空调 WiFi 红外发射器固件
 * =============================
 * 配合仓库根目录的 aircon.html 使用：iPhone → WiFi → 本设备 → 红外 → 空调
 *
 * 支持 ESP32 与 ESP8266（NodeMCU / Wemos D1 mini 等）。
 * 依赖库（Arduino IDE 库管理器安装）：
 *   - IRremoteESP8266 (by David Conran 等)
 *
 * 接线（默认 IR_LED_PIN = 4，即 D1 mini 的 D2 / ESP32 的 GPIO4）：
 *   GPIO4 ── 470Ω ── 三极管基极(S8050/2N2222)
 *   3.3V/5V ── 红外LED(940nm)正极 ── LED负极 ── 三极管集电极
 *   三极管发射极 ── GND
 *   （低功率场景可省三极管：GPIO4 ── 100Ω ── IR LED ── GND，距离较近）
 *
 * 使用：
 *   1. 修改下方 WIFI_SSID / WIFI_PASS 后烧录
 *   2. 手机连同一 WiFi，浏览器打开 http://aircon.local （或串口打印的 IP）
 *   3. 即可看到遥控界面，添加到主屏幕当 App 用
 *
 * 协议说明：
 *   默认使用 IRDaikinESP（大金 280bit 协议，覆盖 ARC433/ARC470 等常见
 *   国内家用系列遥控器）。若空调无反应，参考 README.md 用 IRrecvDumpV2
 *   抓取原遥控器信号确认协议型号，再改用 IRDaikin2 / IRDaikin216 等类。
 */

#include <Arduino.h>
#ifdef ESP32
  #include <WiFi.h>
  #include <WebServer.h>
  #include <ESPmDNS.h>
  WebServer server(80);
#else
  #include <ESP8266WiFi.h>
  #include <ESP8266WebServer.h>
  #include <ESP8266mDNS.h>
  ESP8266WebServer server(80);
#endif

#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <ir_Daikin.h>
#include "web_ui.h"

// ======== 需要修改的配置 ========
const char* WIFI_SSID = "你的WiFi名称";
const char* WIFI_PASS = "你的WiFi密码";
const char* MDNS_NAME = "aircon";      // 访问地址 http://aircon.local
const uint16_t IR_LED_PIN = 4;         // 红外 LED 引脚
// ================================

IRDaikinESP ac(IR_LED_PIN);

// 应用层状态（fan: "auto"/"quiet"/"1".."5"）
struct {
  bool power = false;
  uint8_t temp = 25;
  String mode = "cool";
  String fan = "auto";
  bool powerful = false;
  bool quiet = false;
} st;

// 定时（millis 到期时刻，0 = 未设定）
unsigned long timerOnAt = 0;
unsigned long timerOffAt = 0;

uint8_t modeToDaikin(const String& m) {
  if (m == "cool") return kDaikinCool;
  if (m == "heat") return kDaikinHeat;
  if (m == "dry")  return kDaikinDry;
  if (m == "fan")  return kDaikinFan;
  return kDaikinAuto;
}

uint8_t fanToDaikin(const String& f) {
  if (f == "auto")  return kDaikinFanAuto;
  if (f == "quiet") return kDaikinFanQuiet;
  int n = f.toInt();
  if (n >= 1 && n <= 5) return kDaikinFanMin + n - 1;
  return kDaikinFanAuto;
}

// 把完整状态编码为大金红外报文并发送（大金协议每次都发整包状态）
void transmit() {
  ac.begin();
  ac.setPower(st.power);
  ac.setTemp(constrain(st.temp, (uint8_t)16, (uint8_t)32));
  ac.setMode(modeToDaikin(st.mode));
  ac.setFan(fanToDaikin(st.fan));
  ac.setPowerful(st.power && st.powerful);
  ac.setQuiet(st.power && st.quiet);
  ac.setSwingVertical(false);
  ac.setSwingHorizontal(false);
  ac.send();
  Serial.printf("[IR] power=%d temp=%d mode=%s fan=%s powerful=%d quiet=%d\n",
                st.power, st.temp, st.mode.c_str(), st.fan.c_str(),
                st.powerful, st.quiet);
}

unsigned long remainMin(unsigned long deadline) {
  if (deadline == 0) return 0;
  long diff = (long)(deadline - millis());
  if (diff <= 0) return 0;
  return (diff + 59999UL) / 60000UL;  // 向上取整到分钟
}

String stateJson() {
  String j = "{";
  j += "\"power\":" + String(st.power ? "true" : "false");
  j += ",\"temp\":" + String(st.temp);
  j += ",\"mode\":\"" + st.mode + "\"";
  j += ",\"fan\":\"" + st.fan + "\"";
  j += ",\"powerful\":" + String(st.powerful ? "true" : "false");
  j += ",\"quiet\":" + String(st.quiet ? "true" : "false");
  j += ",\"timerOnMin\":" + String(remainMin(timerOnAt));
  j += ",\"timerOffMin\":" + String(remainMin(timerOffAt));
  j += "}";
  return j;
}

void sendJson(const String& body) {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", body);
}

void handleRoot() {
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "text/html; charset=utf-8", WEB_UI);
}

void handleState() { sendJson(stateJson()); }

void handleSet() {
  if (server.hasArg("power")) st.power = (server.arg("power") == "on" || server.arg("power") == "1");
  if (server.hasArg("temp")) {
    int t = server.arg("temp").toInt();
    if (t >= 16 && t <= 32) st.temp = t;
  }
  if (server.hasArg("mode")) {
    String m = server.arg("mode");
    if (m == "auto" || m == "cool" || m == "heat" || m == "dry" || m == "fan") st.mode = m;
  }
  if (server.hasArg("fan")) {
    String f = server.arg("fan");
    if (f == "auto" || f == "quiet" || (f.toInt() >= 1 && f.toInt() <= 5)) st.fan = f;
  }
  if (server.hasArg("powerful")) st.powerful = (server.arg("powerful") == "1");
  if (server.hasArg("quiet")) st.quiet = (server.arg("quiet") == "1");

  transmit();
  sendJson(stateJson());
}

void handleTimer() {
  if (server.hasArg("cancel")) {
    timerOnAt = 0;
    timerOffAt = 0;
  }
  if (server.hasArg("on")) {
    long m = server.arg("on").toInt();
    if (m > 0 && m <= 1440) timerOnAt = millis() + (unsigned long)m * 60000UL;
  }
  if (server.hasArg("off")) {
    long m = server.arg("off").toInt();
    if (m > 0 && m <= 1440) timerOffAt = millis() + (unsigned long)m * 60000UL;
  }
  sendJson(stateJson());
}

void setup() {
  Serial.begin(115200);
  ac.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("\n连接 WiFi ");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.printf("\n已连接，IP: %s\n", WiFi.localIP().toString().c_str());

  if (MDNS.begin(MDNS_NAME)) {
    Serial.printf("mDNS: http://%s.local\n", MDNS_NAME);
  }

  server.on("/", handleRoot);
  server.on("/aircon.html", handleRoot);
  server.on("/api/state", handleState);
  server.on("/api/set", handleSet);
  server.on("/api/timer", handleTimer);
  server.onNotFound([]() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(404, "text/plain", "Not Found");
  });
  server.begin();
  Serial.println("HTTP 服务已启动");
}

void loop() {
  server.handleClient();
#ifndef ESP32
  MDNS.update();
#endif

  // 定时到点：切换电源并发码
  if (timerOnAt != 0 && (long)(millis() - timerOnAt) >= 0) {
    timerOnAt = 0;
    st.power = true;
    transmit();
    Serial.println("[定时] 开机");
  }
  if (timerOffAt != 0 && (long)(millis() - timerOffAt) >= 0) {
    timerOffAt = 0;
    st.power = false;
    st.powerful = false;
    transmit();
    Serial.println("[定时] 关机");
  }
}
