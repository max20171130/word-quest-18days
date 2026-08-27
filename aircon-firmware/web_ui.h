// 本文件由 make_web_ui.py 从 ../aircon.html 自动生成，请勿手改
#pragma once
#include <pgmspace.h>

static const char WEB_UI[] PROGMEM = R"rawui(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, viewport-fit=cover, user-scalable=no">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="default">
<meta name="apple-mobile-web-app-title" content="空调遥控">
<title>大金空调遥控</title>
<style>
  * { margin: 0; padding: 0; box-sizing: border-box; -webkit-tap-highlight-color: transparent; }
  html, body { height: 100%; }
  body {
    font-family: -apple-system, "PingFang SC", "Helvetica Neue", "Microsoft YaHei", sans-serif;
    background: #d8d2c4;
    display: flex; justify-content: center;
    padding: env(safe-area-inset-top) 12px calc(env(safe-area-inset-bottom) + 16px);
    user-select: none; -webkit-user-select: none;
  }
  .remote {
    width: 100%; max-width: 400px;
    background: #f4efe2;
    border-radius: 26px;
    border: 1px solid #cfc7b2;
    box-shadow: 0 10px 30px rgba(80,70,40,.25), inset 0 1px 0 #fffdf5;
    padding: 16px 16px 20px;
    margin-top: 10px;
    height: fit-content;
  }
  .brand {
    display: flex; align-items: center; justify-content: space-between;
    padding: 2px 6px 10px;
  }
  .brand .logo { font-weight: 800; letter-spacing: 2px; color: #1a3f8f; font-size: 15px; font-style: italic; }
  .brand .right { display: flex; align-items: center; gap: 8px; }
  .conn { display: flex; align-items: center; gap: 5px; font-size: 11px; color: #8a8270; }
  .conn .dot { width: 8px; height: 8px; border-radius: 50%; background: #c0392b; transition: background .3s; }
  .conn.ok .dot { background: #27ae60; }
  .gear {
    border: none; background: #e7e0cd; color: #6b6350;
    width: 30px; height: 30px; border-radius: 50%; font-size: 15px; cursor: pointer;
  }

  /* ---- LCD ---- */
  .lcd-frame { background: #8fb8bc; border-radius: 14px; padding: 9px; box-shadow: inset 0 2px 5px rgba(0,0,0,.18); }
  .lcd {
    background: #c6cec0; border-radius: 8px; padding: 12px 14px 10px;
    box-shadow: inset 0 2px 8px rgba(40,60,40,.25);
    color: #37423a; min-height: 128px;
    display: flex; flex-direction: column; justify-content: space-between;
  }
  .lcd-top { display: flex; justify-content: space-between; align-items: flex-start; font-size: 12px; font-weight: 600; }
  .lcd-mode { background: rgba(55,66,58,.12); border: 1px solid rgba(55,66,58,.35); border-radius: 4px; padding: 2px 7px; }
  .lcd-badges { display: flex; gap: 5px; flex-wrap: wrap; justify-content: flex-end; }
  .lcd-badge { font-size: 10px; border: 1px solid rgba(55,66,58,.4); border-radius: 3px; padding: 1px 5px; display: none; }
  .lcd-badge.show { display: inline-block; }
  .lcd-mid { display: flex; align-items: baseline; justify-content: center; gap: 4px; }
  .lcd-temp {
    font-size: 58px; font-weight: 700; line-height: 1;
    font-family: "SF Mono", "DIN Alternate", Menlo, monospace;
    letter-spacing: -2px;
  }
  .lcd-unit { font-size: 20px; font-weight: 600; }
  .lcd-bottom { display: flex; justify-content: space-between; align-items: flex-end; font-size: 11px; font-weight: 600; }
  .fan-bars { display: flex; align-items: flex-end; gap: 3px; height: 18px; }
  .fan-bars i { width: 6px; background: rgba(55,66,58,.2); border-radius: 1px; }
  .fan-bars i.on { background: #37423a; }
  .fan-bars i:nth-child(1){height:6px}.fan-bars i:nth-child(2){height:9px}
  .fan-bars i:nth-child(3){height:12px}.fan-bars i:nth-child(4){height:15px}.fan-bars i:nth-child(5){height:18px}
  .lcd.off .lcd-temp, .lcd.off .lcd-unit { opacity: .18; }
  .lcd-timerline { font-size: 11px; font-weight: 600; min-height: 14px; text-align: center; color: #37423a; }

  /* ---- 主按键区 ---- */
  .row-main { display: flex; gap: 12px; margin-top: 16px; align-items: stretch; }
  .presets { flex: 1; display: flex; flex-direction: column; gap: 8px; }
  .btn {
    border: none; cursor: pointer; font-family: inherit;
    transition: transform .05s, filter .1s;
  }
  .btn:active { transform: scale(.96); filter: brightness(.93); }
  .btn-green {
    background: linear-gradient(#bfe3c8, #9fd0ab);
    border: 1px solid #82b591; border-radius: 12px;
    color: #2c5e3c; font-size: 13px; font-weight: 700;
    padding: 10px 6px; flex: 1;
    box-shadow: 0 2px 0 #7aa886;
  }
  .btn-green.active { background: linear-gradient(#5cb977, #3f9e5c); color: #fff; box-shadow: inset 0 2px 4px rgba(0,0,0,.25); }
  .col-power { flex: 1.1; display: flex; flex-direction: column; align-items: center; gap: 6px; }
  .power-label { font-size: 13px; font-weight: 700; color: #6b6350; }
  .btn-power {
    width: 84px; height: 84px; border-radius: 50%;
    background: radial-gradient(circle at 35% 30%, #ffd968, #f5b62e 70%);
    border: 1px solid #d99e1f;
    box-shadow: 0 4px 0 #c08c1a, 0 6px 12px rgba(0,0,0,.15);
    font-size: 17px; font-weight: 800; color: #7a5c07;
  }
  .btn-power:active { box-shadow: 0 1px 0 #c08c1a; transform: translateY(3px); }

  /* ---- 温度 ---- */
  .temp-ctl { margin-top: 16px; display: flex; align-items: center; gap: 10px; }
  .temp-ctl .label { font-size: 14px; font-weight: 700; color: #6b6350; width: 40px; text-align: center; }
  .btn-temp {
    flex: 1; padding: 14px 0; font-size: 20px; font-weight: 700; color: #7a5c07;
    background: linear-gradient(#fbe6a8, #f3d477);
    border: 1px solid #d9bb55; border-radius: 14px;
    box-shadow: 0 3px 0 #c7a844;
  }

  /* ---- 模式 / 风量 ---- */
  .section { margin-top: 16px; }
  .section .sec-label { font-size: 12px; font-weight: 700; color: #8a8270; margin-bottom: 7px; padding-left: 2px; }
  .chips { display: flex; gap: 6px; }
  .chip {
    flex: 1; padding: 9px 0; font-size: 13px; font-weight: 600;
    background: #fffdf3; color: #6b6350;
    border: 1px solid #d5cdb8; border-radius: 10px;
    box-shadow: 0 2px 0 #cfc7b2;
  }
  .chip.active { background: #3a7bd5; border-color: #2f66b3; color: #fff; box-shadow: inset 0 2px 4px rgba(0,0,0,.25); }
  .chips.fan .chip { font-size: 12px; padding: 8px 0; }

  /* ---- 定时区 ---- */
  .timer-panel {
    margin-top: 18px; background: #79c1c4; border-radius: 16px;
    padding: 12px; box-shadow: inset 0 1px 3px rgba(0,0,0,.12);
  }
  .timer-panel .sec-label { color: #16575a; margin-bottom: 8px; font-size: 12px; font-weight: 800; }
  .timer-durs { display: flex; gap: 6px; margin-bottom: 9px; }
  .tchip {
    flex: 1; padding: 7px 0; font-size: 12px; font-weight: 700;
    background: #a8dadd; color: #16575a; border: 1px solid #6fb0b3; border-radius: 8px;
  }
  .tchip.active { background: #16575a; color: #fff; border-color: #0f4245; }
  .timer-btns { display: flex; gap: 8px; }
  .btn-cream {
    flex: 1; padding: 11px 4px; font-size: 13px; font-weight: 700; color: #6b6350;
    background: linear-gradient(#fffbe9, #f1ead2);
    border: 1px solid #cfc7b2; border-radius: 10px;
    box-shadow: 0 2px 0 #b8b09a;
  }

  .foot { margin-top: 14px; text-align: center; font-size: 11px; color: #a49b85; }

  /* ---- 设置弹层 ---- */
  .modal-mask {
    position: fixed; inset: 0; background: rgba(0,0,0,.45);
    display: none; align-items: center; justify-content: center; z-index: 50; padding: 20px;
  }
  .modal-mask.show { display: flex; }
  .modal {
    background: #fffdf5; border-radius: 18px; padding: 20px; width: 100%; max-width: 360px;
  }
  .modal h3 { font-size: 16px; color: #4a4436; margin-bottom: 12px; }
  .modal label { font-size: 12px; color: #8a8270; display: block; margin-bottom: 5px; }
  .modal input {
    width: 100%; padding: 11px 12px; font-size: 15px;
    border: 1px solid #d5cdb8; border-radius: 10px; background: #fff;
    color: #4a4436; outline: none;
  }
  .modal .hint { font-size: 11px; color: #a49b85; line-height: 1.6; margin-top: 10px; }
  .modal .mrow { display: flex; gap: 8px; margin-top: 16px; }
  .modal .mbtn { flex: 1; padding: 11px 0; border-radius: 10px; border: none; font-size: 14px; font-weight: 700; cursor: pointer; }
  .mbtn.save { background: #3a7bd5; color: #fff; }
  .mbtn.cancel { background: #e7e0cd; color: #6b6350; }

  .toast {
    position: fixed; left: 50%; bottom: calc(env(safe-area-inset-bottom) + 30px);
    transform: translateX(-50%) translateY(20px);
    background: rgba(40,40,35,.92); color: #fff; font-size: 13px;
    padding: 9px 18px; border-radius: 20px; opacity: 0; pointer-events: none;
    transition: opacity .25s, transform .25s; z-index: 60; white-space: nowrap;
  }
  .toast.show { opacity: 1; transform: translateX(-50%) translateY(0); }
</style>
</head>
<body>
<div class="remote">
  <div class="brand">
    <span class="logo">DAIKIN</span>
    <div class="right">
      <div class="conn" id="conn"><span class="dot"></span><span id="connText">未连接</span></div>
      <button class="gear btn" id="gearBtn" title="设置">⚙︎</button>
    </div>
  </div>

  <div class="lcd-frame">
    <div class="lcd off" id="lcd">
      <div class="lcd-top">
        <span class="lcd-mode" id="lcdMode">— 关机 —</span>
        <span class="lcd-badges">
          <span class="lcd-badge" id="bPowerful">强力</span>
          <span class="lcd-badge" id="bQuiet">外机静音</span>
          <span class="lcd-badge" id="bAway">离家</span>
        </span>
      </div>
      <div class="lcd-mid">
        <span class="lcd-temp" id="lcdTemp">25</span>
        <span class="lcd-unit">℃</span>
      </div>
      <div class="lcd-timerline" id="lcdTimer"></div>
      <div class="lcd-bottom">
        <span id="lcdFanText">风量 自动</span>
        <span class="fan-bars" id="fanBars"><i></i><i></i><i></i><i></i><i></i></span>
      </div>
    </div>
  </div>

  <div class="row-main">
    <div class="presets">
      <button class="btn btn-green" id="awayBtn">🏠 离家运转</button>
      <button class="btn btn-green" id="powerfulBtn">💪 强力运转</button>
      <button class="btn btn-green" id="quietBtn">🔇 外机静音</button>
    </div>
    <div class="col-power">
      <span class="power-label">⏻ 开/关</span>
      <button class="btn btn-power" id="powerBtn">开/关</button>
    </div>
  </div>

  <div class="temp-ctl">
    <button class="btn btn-temp" id="tempDown">▼</button>
    <span class="label">温度</span>
    <button class="btn btn-temp" id="tempUp">▲</button>
  </div>

  <div class="section">
    <div class="sec-label">运转模式</div>
    <div class="chips" id="modeChips">
      <button class="btn chip" data-mode="auto">自动</button>
      <button class="btn chip" data-mode="cool">制冷</button>
      <button class="btn chip" data-mode="heat">制热</button>
      <button class="btn chip" data-mode="dry">除湿</button>
      <button class="btn chip" data-mode="fan">送风</button>
    </div>
  </div>

  <div class="section">
    <div class="sec-label">🌀 风量</div>
    <div class="chips fan" id="fanChips">
      <button class="btn chip" data-fan="auto">自动</button>
      <button class="btn chip" data-fan="quiet">静</button>
      <button class="btn chip" data-fan="1">1</button>
      <button class="btn chip" data-fan="2">2</button>
      <button class="btn chip" data-fan="3">3</button>
      <button class="btn chip" data-fan="4">4</button>
      <button class="btn chip" data-fan="5">5</button>
    </div>
  </div>

  <div class="timer-panel">
    <div class="sec-label">⏱ 定时</div>
    <div class="timer-durs" id="timerDurs">
      <button class="btn tchip" data-min="30">30分</button>
      <button class="btn tchip active" data-min="60">1时</button>
      <button class="btn tchip" data-min="120">2时</button>
      <button class="btn tchip" data-min="240">4时</button>
      <button class="btn tchip" data-min="480">8时</button>
    </div>
    <div class="timer-btns">
      <button class="btn btn-cream" id="timerOnBtn">定时开机</button>
      <button class="btn btn-cream" id="timerOffBtn">定时关机</button>
      <button class="btn btn-cream" id="timerCancelBtn">定时取消</button>
    </div>
  </div>

  <div class="foot">通过 WiFi 红外发射器控制 · 需先配置设备地址</div>
</div>

<div class="modal-mask" id="modalMask">
  <div class="modal">
    <h3>⚙︎ 设备设置</h3>
    <label>红外发射器地址（IP 或域名）</label>
    <input type="text" id="addrInput" placeholder="例如 aircon.local 或 192.168.1.50"
           autocapitalize="off" autocorrect="off" spellcheck="false">
    <div class="hint">
      控制页面需要配合 ESP32/ESP8266 红外发射器使用（固件在仓库 aircon-firmware/ 目录，含硬件清单与刷机说明）。
      发射器与手机连接同一个 WiFi 后，这里填它的地址即可。
      直接从发射器打开 http://aircon.local 也能使用本页面。
    </div>
    <div class="mrow">
      <button class="mbtn cancel" id="modalCancel">取消</button>
      <button class="mbtn save" id="modalSave">保存</button>
    </div>
  </div>
</div>

<div class="toast" id="toast"></div>

<script>
(function () {
  'use strict';

  var MODE_NAMES = { auto: '自动', cool: '制冷', heat: '制热', dry: '除湿', fan: '送风' };
  var MODE_ICONS = { auto: '🅰', cool: '❄️', heat: '☀️', dry: '💧', fan: '🌀' };

  // 空调完整状态（每次发送整包，与大金红外协议一致）
  var state = {
    power: false, temp: 25, mode: 'cool', fan: 'auto',
    powerful: false, quiet: false, away: false,
    timerOnMin: 0, timerOffMin: 0   // 剩余分钟，0 = 未设定
  };
  var savedBeforeAway = null;
  var timerDurMin = 60;
  var online = false;

  // ---- 设备地址 ----
  function deviceAddr() {
    var saved = null;
    try { saved = localStorage.getItem('acAddr'); } catch (e) {}
    if (saved) return saved;
    // 页面若由发射器自己服务（同源），直接用当前主机
    if (location.protocol === 'http:' && location.hostname) return location.host;
    return '';
  }
  function apiBase() {
    var a = deviceAddr();
    return a ? 'http://' + a : '';
  }

  // ---- UI 渲染 ----
  function $(id) { return document.getElementById(id); }
  function render() {
    var lcd = $('lcd');
    lcd.classList.toggle('off', !state.power);
    $('lcdMode').textContent = state.power
      ? (MODE_ICONS[state.mode] + ' ' + MODE_NAMES[state.mode])
      : '— 关机 —';
    $('lcdTemp').textContent = state.temp;
    $('bPowerful').classList.toggle('show', state.power && state.powerful);
    $('bQuiet').classList.toggle('show', state.power && state.quiet);
    $('bAway').classList.toggle('show', state.away);

    var fanLabel = state.fan === 'auto' ? '自动' : (state.fan === 'quiet' ? '静音' : state.fan + ' 档');
    $('lcdFanText').textContent = '风量 ' + fanLabel;
    var bars = $('fanBars').children;
    var lit = state.fan === 'auto' ? 3 : (state.fan === 'quiet' ? 1 : parseInt(state.fan, 10));
    for (var i = 0; i < bars.length; i++) bars[i].classList.toggle('on', i < lit);

    var tl = [];
    if (state.timerOnMin > 0) tl.push('⏱ ' + fmtMin(state.timerOnMin) + '后开机');
    if (state.timerOffMin > 0) tl.push('⏱ ' + fmtMin(state.timerOffMin) + '后关机');
    $('lcdTimer').textContent = tl.join('　');

    $('powerfulBtn').classList.toggle('active', state.powerful);
    $('quietBtn').classList.toggle('active', state.quiet);
    $('awayBtn').classList.toggle('active', state.away);

    eachChip('modeChips', function (c) { c.classList.toggle('active', c.dataset.mode === state.mode); });
    eachChip('fanChips', function (c) { c.classList.toggle('active', c.dataset.fan === state.fan); });
  }
  function eachChip(id, fn) {
    var cs = $(id).children;
    for (var i = 0; i < cs.length; i++) fn(cs[i]);
  }
  function fmtMin(m) {
    if (m >= 60) {
      var h = Math.floor(m / 60), r = m % 60;
      return r ? h + '时' + r + '分' : h + '小时';
    }
    return m + '分钟';
  }
  function setConn(ok) {
    online = ok;
    var c = $('conn');
    c.classList.toggle('ok', ok);
    $('connText').textContent = ok ? '已连接' : '未连接';
  }
  var toastTimer = null;
  function toast(msg) {
    var t = $('toast');
    t.textContent = msg;
    t.classList.add('show');
    clearTimeout(toastTimer);
    toastTimer = setTimeout(function () { t.classList.remove('show'); }, 1800);
  }

  // ---- 与发射器通信 ----
  function req(path, cb) {
    var base = apiBase();
    if (!base) { setConn(false); if (cb) cb(null); return; }
    var ctrl = new AbortController();
    var to = setTimeout(function () { ctrl.abort(); }, 4000);
    fetch(base + path, { signal: ctrl.signal, cache: 'no-store' })
      .then(function (r) { return r.json(); })
      .then(function (j) { clearTimeout(to); setConn(true); if (cb) cb(j); })
      .catch(function () { clearTimeout(to); setConn(false); if (cb) cb(null); });
  }

  var sendPending = null;
  function sendState() {
    render();
    // 合并 400ms 内的连续操作（如连按温度键），只发最后一次
    clearTimeout(sendPending);
    sendPending = setTimeout(doSend, 400);
  }
  function doSend() {
    var q = '/api/set?power=' + (state.power ? 'on' : 'off') +
      '&temp=' + state.temp + '&mode=' + state.mode + '&fan=' + state.fan +
      '&powerful=' + (state.powerful ? 1 : 0) + '&quiet=' + (state.quiet ? 1 : 0);
    req(q, function (j) {
      if (!j) toast('未连接到发射器，仅本机预览');
    });
  }
  function applyRemote(j) {
    if (!j) return;
    state.power = !!j.power;
    state.temp = j.temp || state.temp;
    state.mode = j.mode || state.mode;
    state.fan = j.fan || state.fan;
    state.powerful = !!j.powerful;
    state.quiet = !!j.quiet;
    state.timerOnMin = j.timerOnMin || 0;
    state.timerOffMin = j.timerOffMin || 0;
    render();
  }
  function syncState() { req('/api/state', applyRemote); }

  // ---- 交互 ----
  $('powerBtn').addEventListener('click', function () {
    state.power = !state.power;
    if (!state.power) { state.powerful = false; state.away = false; savedBeforeAway = null; }
    sendState();
  });
  $('tempUp').addEventListener('click', function () {
    if (state.temp < 32) { state.temp++; state.away = false; sendState(); }
  });
  $('tempDown').addEventListener('click', function () {
    if (state.temp > 16) { state.temp--; state.away = false; sendState(); }
  });
  $('modeChips').addEventListener('click', function (e) {
    var m = e.target.dataset && e.target.dataset.mode;
    if (!m) return;
    state.mode = m; state.away = false;
    if (!state.power) state.power = true;
    sendState();
  });
  $('fanChips').addEventListener('click', function (e) {
    var f = e.target.dataset && e.target.dataset.fan;
    if (!f) return;
    state.fan = f;
    sendState();
  });
  $('powerfulBtn').addEventListener('click', function () {
    state.powerful = !state.powerful;
    if (state.powerful) { state.quiet = false; if (!state.power) state.power = true; }
    sendState();
  });
  $('quietBtn').addEventListener('click', function () {
    state.quiet = !state.quiet;
    if (state.quiet) state.powerful = false;
    sendState();
  });
  // 离家运转：节能保持模式（制冷季 28℃ / 制热季 15℃，低风量）；再按一次恢复原设定
  $('awayBtn').addEventListener('click', function () {
    if (!state.away) {
      savedBeforeAway = { temp: state.temp, mode: state.mode, fan: state.fan };
      var month = new Date().getMonth() + 1;
      var summer = month >= 5 && month <= 10;
      state.mode = summer ? 'cool' : 'heat';
      state.temp = summer ? 28 : 15;
      state.fan = 'quiet';
      state.powerful = false;
      state.power = true;
      state.away = true;
      toast(summer ? '离家运转：制冷 28℃ 节能保持' : '离家运转：制热 15℃ 节能保持');
    } else {
      state.away = false;
      if (savedBeforeAway) {
        state.temp = savedBeforeAway.temp;
        state.mode = savedBeforeAway.mode;
        state.fan = savedBeforeAway.fan;
        savedBeforeAway = null;
      }
      toast('已恢复原设定');
    }
    sendState();
  });

  // ---- 定时 ----
  $('timerDurs').addEventListener('click', function (e) {
    var m = e.target.dataset && e.target.dataset.min;
    if (!m) return;
    timerDurMin = parseInt(m, 10);
    eachChip('timerDurs', function (c) { c.classList.toggle('active', c === e.target); });
  });
  $('timerOnBtn').addEventListener('click', function () {
    req('/api/timer?on=' + timerDurMin, function (j) {
      if (j) { applyRemote(j); toast(fmtMin(timerDurMin) + '后自动开机'); }
      else toast('未连接，无法设定时');
    });
  });
  $('timerOffBtn').addEventListener('click', function () {
    req('/api/timer?off=' + timerDurMin, function (j) {
      if (j) { applyRemote(j); toast(fmtMin(timerDurMin) + '后自动关机'); }
      else toast('未连接，无法设定时');
    });
  });
  $('timerCancelBtn').addEventListener('click', function () {
    req('/api/timer?cancel=1', function (j) {
      if (j) { applyRemote(j); toast('已取消定时'); }
      else { state.timerOnMin = 0; state.timerOffMin = 0; render(); }
    });
  });

  // ---- 设置弹层 ----
  $('gearBtn').addEventListener('click', function () {
    $('addrInput').value = deviceAddr();
    $('modalMask').classList.add('show');
  });
  $('modalCancel').addEventListener('click', function () {
    $('modalMask').classList.remove('show');
  });
  $('modalSave').addEventListener('click', function () {
    var v = $('addrInput').value.trim().replace(/^https?:\/\//, '').replace(/\/+$/, '');
    try { localStorage.setItem('acAddr', v); } catch (e) {}
    $('modalMask').classList.remove('show');
    toast(v ? '已保存，正在连接…' : '已清除地址');
    syncState();
  });
  $('modalMask').addEventListener('click', function (e) {
    if (e.target === this) this.classList.remove('show');
  });

  // https 页面无法访问局域网 http 设备时给出提示
  if (location.protocol === 'https:') {
    setTimeout(function () {
      if (!online) toast('提示：请从发射器地址 http://aircon.local 打开本页');
    }, 2500);
  }

  render();
  syncState();
  setInterval(syncState, 15000);  // 定期同步（含定时倒计时）
})();
</script>
</body>
</html>
)rawui";
