// AUTO-GENERATED FILE — DO NOT EDIT DIRECTLY.
// Source: web/index.html
// Regenerate with: .venv\Scripts\python.exe scripts\sync_web_header.py

#pragma once
#include <pgmspace.h>

const char WEB_DASHBOARD_HTML[] PROGMEM = R"RAW_HTML(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Smart Bridge Health &amp; Industrial Load Monitor</title>
<style>
:root{
  --bg:#061426;
  --panel:#0b1e33;
  --panel2:#102740;
  --border:#244563;
  --text:#f3f7ff;
  --muted:#a9bdd2;
  --green:#16e6a5;
  --cyan:#19d7dc;
  --red:#ff5a76;
  --amber:#ffb84d;
  --blue:#2b9fdf;
}
*{box-sizing:border-box}
body{
  margin:0;
  background:radial-gradient(ellipse at 50% 0%,#123a59 0%,var(--bg) 55%);
  color:var(--text);
  font-family:Arial,Helvetica,sans-serif;
  padding:24px;
  min-height:100vh;
}
.wrap{max-width:1180px;margin:auto}
header{display:flex;align-items:center;justify-content:space-between;gap:18px;margin:0 0 18px;flex-wrap:wrap}
.brand{display:flex;align-items:center;gap:18px}
.logo{
  width:78px;height:78px;border:2px solid var(--green);border-radius:22px;
  display:grid;place-items:center;color:var(--green);font-size:36px;flex-shrink:0;
  box-shadow:0 0 18px rgba(22,230,165,.18);
}
h1{font-size:clamp(20px,2.8vw,34px);letter-spacing:1.4px;margin:0 0 6px}
.subtitle{font-size:clamp(12px,1.7vw,17px);color:var(--muted);letter-spacing:1px}
.header-controls{display:flex;align-items:center;gap:12px;flex-wrap:wrap}
.demo-toggle{
  display:flex;align-items:center;gap:10px;
  background:rgba(16,39,64,.9);border:1px solid var(--border);
  border-radius:30px;padding:8px 16px;cursor:pointer;user-select:none;
  transition:border-color .2s,box-shadow .2s;
}
.demo-toggle:hover{border-color:var(--cyan)}
.demo-toggle.active{border-color:var(--amber);box-shadow:0 0 16px rgba(255,184,77,.2)}
.demo-toggle input{accent-color:var(--amber);width:17px;height:17px;cursor:pointer;margin:0}
.demo-toggle-text{display:flex;flex-direction:column;line-height:1.15}
.demo-toggle-title{font-size:13px;font-weight:bold;letter-spacing:.6px;color:var(--text)}
.demo-toggle-sub{font-size:10px;color:var(--amber);letter-spacing:.4px}
.pill{
  border:1px solid var(--red);color:var(--red);border-radius:30px;
  padding:11px 20px;font-weight:bold;white-space:nowrap;font-size:14px;letter-spacing:.6px;
}
.pill.online{border-color:var(--green);color:var(--green)}
.pill.demo{border-color:var(--amber);color:var(--amber)}

.banner-slot{
  min-height:58px;margin-bottom:14px;display:flex;align-items:stretch;
}
.alert-slot{
  min-height:48px;margin-bottom:14px;display:flex;align-items:stretch;
}
.banner{
  width:100%;display:flex;align-items:center;justify-content:space-between;gap:14px;flex-wrap:wrap;
  border-radius:18px;padding:11px 18px;font-size:14px;font-weight:bold;
  transition:background-color .2s,border-color .2s,color .2s;
}
.banner-idle{
  background:rgba(16,39,64,.45);border:1px solid rgba(36,69,99,.7);color:var(--muted);font-weight:normal;
}
.banner-safe{
  background:rgba(22,230,165,.07);border:1px solid rgba(22,230,165,.35);color:#9bf7da;font-weight:bold;
}
.banner-demo{
  background:rgba(255,184,77,.12);border:1px solid var(--amber);color:#ffd58a;
}
.banner-overload{
  background:rgba(255,90,118,.16);border:2px solid var(--red);color:#ffd6de;
  box-shadow:0 0 24px rgba(255,90,118,.28);
  animation:pulseAlert 1.2s ease-in-out infinite;
}
.banner-info{
  background:rgba(43,159,223,.12);border:1px solid var(--blue);color:#bfe8ff;font-weight:normal;
}
@keyframes pulseAlert{
  0%,100%{box-shadow:0 0 14px rgba(255,90,118,.22)}
  50%{box-shadow:0 0 28px rgba(255,90,118,.48)}
}
.demo-controls{display:flex;align-items:center;gap:8px;flex-wrap:wrap}
.mini-btn{
  border:1px solid var(--border);background:#132c45;color:var(--text);
  border-radius:12px;padding:7px 12px;font-size:12px;font-weight:bold;cursor:pointer;min-width:auto;
}
.mini-btn:hover{filter:brightness(1.15)}
.mini-btn.danger{border-color:var(--red);color:#ffd0d9;background:#3a1726}

.panel,.tile{
  background:linear-gradient(145deg,rgba(14,35,58,.97),rgba(7,24,42,.97));
  border:1px solid var(--border);border-radius:24px;box-shadow:0 10px 30px #0003;
  transition:border-color .2s,box-shadow .2s;
}
.panel{padding:22px;margin-bottom:14px}
.panel.overload-active{border-color:var(--red);box-shadow:0 0 32px rgba(255,90,118,.24)}
.panel-top{
  display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap;
  margin-bottom:8px;
}
.section-title{color:#c9d8e9;letter-spacing:4px;font-size:18px;font-weight:bold;margin:0}
.threshold-box{
  display:flex;align-items:center;gap:8px;font-size:13px;color:var(--muted);
  background:rgba(16,39,64,.85);border:1px solid var(--border);border-radius:14px;padding:6px 12px;
}
.threshold-box input{
  width:78px;background:#07182a;border:1px solid var(--border);border-radius:8px;
  color:var(--text);padding:4px 8px;font-size:14px;font-weight:bold;text-align:right;
}
.gauge-area{max-width:720px;margin:auto;text-align:center}
.gauge{width:min(100%,540px);height:auto;display:block;margin:0 auto}
.value{font-size:clamp(42px,7vw,66px);font-weight:700;fill:var(--text);transition:fill .2s}
.value.overload{fill:var(--red)}
.unit{font-size:32px;font-weight:bold;fill:var(--green);transition:fill .2s}
.unit.overload{fill:var(--red)}
.gauge-label{font-size:20px;fill:var(--muted)}
.overrange-tag{
  display:inline-flex;align-items:center;visibility:hidden;height:26px;margin:0 auto 8px;
  padding:4px 12px;border-radius:999px;
  background:rgba(255,90,118,.18);border:1px solid var(--red);color:#ffd0d9;
  font-size:12px;font-weight:bold;letter-spacing:.8px;
}
.overrange-tag.show{visibility:visible}
.range-row{display:flex;justify-content:space-between;color:#d0ddec;font-size:18px;margin:0 3% 10px}
.rangebar{height:14px;border-radius:20px;background:#294967;overflow:hidden;margin:0 2% 22px}
.rangefill{
  height:100%;width:50%;background:linear-gradient(90deg,var(--cyan),var(--green));
  border-radius:20px;transition:width .2s,background .2s;
}
.rangefill.overload{background:linear-gradient(90deg,#ff7185,#ff3b5c)}
.actions{display:flex;gap:18px;justify-content:center;flex-wrap:wrap}
button{
  border:1px solid var(--border);border-radius:18px;padding:15px 25px;
  background:#132c45;color:white;font-size:18px;font-weight:bold;cursor:pointer;min-width:190px;
  transition:filter .15s,opacity .15s;
}
button.primary{background:linear-gradient(90deg,#12d99d,#1ce8b1);color:#03251e;border:0}
button:hover:not(:disabled){filter:brightness(1.12)}
button:disabled{opacity:.45;cursor:not-allowed}
.action-note{
  text-align:center;font-size:13px;color:var(--muted);margin-top:12px;min-height:18px;
}
.action-note.err{color:var(--red)}
.action-note.ok{color:var(--green)}

.tiles{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:14px;margin-bottom:14px}
.tile{padding:18px 22px;display:flex;align-items:center;gap:18px;min-height:105px}
.tile-icon{
  width:56px;height:56px;border-radius:18px;background:#07384a;color:var(--cyan);
  display:grid;place-items:center;font-size:29px;flex-shrink:0;
}
.tile-label{font-size:15px;color:var(--muted);margin-bottom:6px}
.tile-value{font-size:25px;font-weight:bold}
.small{font-size:14px;color:var(--muted);margin-top:4px}

.graph-head{display:flex;justify-content:space-between;align-items:center;gap:10px;margin-bottom:12px;flex-wrap:wrap}
.graph-head h2,.info h2{font-size:23px;margin:0;letter-spacing:.5px}
.waiting{border:1px solid var(--blue);color:#38c7ff;padding:9px 14px;border-radius:25px;font-size:14px}
.waiting.ok{border-color:var(--green);color:var(--green)}
.waiting.warn{border-color:var(--amber);color:var(--amber)}
.waiting.err{border-color:var(--red);color:var(--red)}
canvas{width:100%;height:270px;display:block}
.buffer-note{font-size:12px;color:var(--muted);margin-top:8px;text-align:right}

.info h2{margin-bottom:12px}
.info-row{display:flex;justify-content:space-between;gap:20px;padding:13px 4px;border-bottom:1px solid #28445d;font-size:17px}
.info-row:last-child{border:0}
.info-row span:first-child{color:#d8e4f1}
.info-row strong{font-weight:500;text-align:right}
.good{color:var(--green)!important}.bad{color:var(--red)!important}.warn{color:var(--amber)!important}
.footer{color:#7892aa;text-align:center;font-size:12px;padding:14px}

@media(max-width:680px){
  body{padding:14px}
  .tiles{grid-template-columns:1fr}
  .panel{padding:16px}
  .logo{width:58px;height:58px;font-size:28px}
  .pill{padding:8px 12px;font-size:13px}
  .info-row{font-size:14px}
  .graph-head h2{font-size:17px}
  button{flex:1;min-width:130px;font-size:15px;padding:13px 16px}
}
</style>
</head>
<body>
<div class="wrap">
<header>
 <div class="brand">
  <div class="logo">⇆</div>
  <div>
   <h1>SMART BRIDGE &amp; LOAD MONITOR</h1>
   <div class="subtitle">IOT STRAIN GAUGE · STRUCTURAL HEALTH &amp; LOAD DASHBOARD</div>
  </div>
 </div>
 <div class="header-controls">
  <label class="demo-toggle" id="demoToggleLabel" title="Toggle local simulated stream for UI testing">
   <input type="checkbox" id="demoToggle">
   <span class="demo-toggle-text">
    <span class="demo-toggle-title">DEMO MODE</span>
    <span class="demo-toggle-sub">SIMULATED DATA — NOT LIVE HARDWARE</span>
   </span>
  </label>
  <div id="topStatus" class="pill">● OFFLINE</div>
 </div>
</header>

<div class="banner-slot">
 <div id="modeBanner" class="banner banner-idle" role="status">
  <span id="modeBannerText">Live Hardware Mode — waiting for ESP8266 controller at /api/status</span>
  <div class="demo-controls" id="demoControls" style="display:none">
   <button type="button" class="mini-btn" id="demoNormalBtn">Normal Load</button>
   <button type="button" class="mini-btn" id="demoHeavyBtn">Heavy Load</button>
   <button type="button" class="mini-btn danger" id="demoOverloadBtn">Simulate Overload (&gt;1500 με)</button>
  </div>
 </div>
</div>

<div class="alert-slot">
 <div id="overloadBanner" class="banner banner-idle" role="status">
  <span id="overloadText">Safe strain monitor armed (±1500 με limit) — waiting for valid reading</span>
 </div>
</div>

<section class="panel" id="gaugePanel">
 <div class="panel-top">
  <div class="section-title">LIVE MEASUREMENT</div>
  <label class="threshold-box" for="thresholdInput">
   <span>Safe Limit (±με):</span>
   <input type="number" id="thresholdInput" value="1500" min="50" max="5000" step="50">
  </label>
 </div>

 <div class="gauge-area">
  <svg class="gauge" viewBox="0 0 540 310" role="img" aria-label="Microstrain gauge">
   <path id="gaugeTrack" d="M90 260 A190 190 0 0 1 450 260" fill="none" stroke="#294967" stroke-width="18" stroke-linecap="round"/>
   <path id="gaugeArc" d="M90 260 A190 190 0 0 1 450 260" fill="none" stroke="#16e6a5" stroke-width="18" stroke-linecap="round" stroke-dasharray="0 1000"/>
   <text id="strainValue" x="270" y="174" text-anchor="middle" class="value">0.000</text>
   <text id="strainUnit" x="270" y="220" text-anchor="middle" class="unit">με</text>
   <text x="270" y="258" text-anchor="middle" class="gauge-label">Microstrain</text>
  </svg>
  <div id="overrangeTag" class="overrange-tag">OVER-RANGE (GAUGE CLAMPED TO ±2000 με)</div>
  <div class="range-row"><span>−2000 με</span><span>STRAIN RANGE</span><span>+2000 με</span></div>
  <div class="rangebar"><div id="rangeFill" class="rangefill"></div></div>
 </div>

 <div class="actions">
  <button class="primary" id="tareBtn" disabled>⟳ &nbsp; ZERO / TARE</button>
  <button id="refreshBtn">⟳ &nbsp; REFRESH</button>
  <button id="saveBtn">⇩ &nbsp; SAVE CSV</button>
 </div>
 <div id="actionNote" class="action-note"></div>
</section>

<div class="tiles">
 <div class="tile"><div class="tile-icon">▦</div><div><div class="tile-label">ADC READING</div><div class="tile-value" id="adc">--</div><div class="small">ADS1115 · Counts</div></div></div>
 <div class="tile"><div class="tile-icon">ϟ</div><div><div class="tile-label">INPUT VOLTAGE</div><div class="tile-value" id="voltage">-- V</div><div class="small">Signal (Differential)</div></div></div>
 <div class="tile"><div class="tile-icon">⌁</div><div><div class="tile-label">CONTROLLER</div><div class="tile-value bad" id="controller">Offline</div><div class="small">ESP8266 NodeMCU</div></div></div>
 <div class="tile"><div class="tile-icon">▱</div><div><div class="tile-label">ADC MODULE</div><div class="tile-value bad" id="adcStatus">Offline</div><div class="small">ADS1115 · I²C</div></div></div>
</div>

<section class="panel">
 <div class="graph-head"><h2>⌁ &nbsp; REAL-TIME STRAIN GRAPH</h2><span id="graphStatus" class="waiting">Waiting for data</span></div>
 <canvas id="chart" width="1100" height="300"></canvas>
 <div class="buffer-note">Rolling 60-second browser buffer (max 120 samples). SAVE CSV exports currently retained samples.</div>
</section>

<section class="panel info">
 <h2>⚙ &nbsp; SYSTEM INFORMATION</h2>
 <div class="info-row"><span>⌁ &nbsp; Wi-Fi Status</span><strong id="wifi" class="bad">Disconnected</strong></div>
 <div class="info-row"><span>↔ &nbsp; I²C Address</span><strong id="i2c">0x48 (Expected)</strong></div>
 <div class="info-row"><span>⟳ &nbsp; Refresh Rate</span><strong id="rate">500 ms</strong></div>
 <div class="info-row"><span>◷ &nbsp; Last Update</span><strong id="lastUpdate">--</strong></div>
 <div class="info-row"><span>ℹ &nbsp; Sensor Diagnostics</span><strong id="sensorMsg">Waiting for controller status</strong></div>
</section>

<div class="footer">Smart Bridge Health &amp; Industrial Load Monitor · ESP8266 + ADS1115 · API Contract: /api/status, /api/data, /api/tare</div>
</div>

<script>
const STATUS_URL = '/api/status';
const DATA_URL = '/api/data';
const TARE_URL = '/api/tare';
const SUPABASE_URL = 'https://zngftbfgzalzkivbmcui.supabase.co';
const SUPABASE_PUBLISHABLE_KEY = 'eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJpc3MiOiJzdXBhYmFzZSIsInJlZiI6InpuZ2Z0YmZnemFsemtpdmJtY3VpIiwicm9sZSI6ImFub24iLCJpYXQiOjE3OTc0NDA0NjUsImV4cCI6MjExMzAxNjQ2NX0.1o6846PKbj5429uoY67ejcBD-ZFl_QIrcHbkds8zJv0';
const POLL_MS = 500;
const CLOUD_POLL_MS = 1000;
const CLOUD_ONLINE_WINDOW_MS = 6000;
const FETCH_TIMEOUT_MS = 2500;
const STALE_AFTER_MS = 3000;
const MAX_POINTS = 120;
const WINDOW_MS = 60000;

function detectCloudMode() {
  const h = window.location.hostname || '';
  const proto = window.location.protocol || '';
  if (proto === 'file:') return false;
  if (h === 'localhost' || h === '127.0.0.1' || h === '[::1]' || h.endsWith('.local')) return false;
  if (/^(192\.168\.|10\.|172\.(1[6-9]|2\d|3[01])\.)/.test(h)) return false;
  return proto === 'https:' || h.includes('vercel.app') || h.length > 0;
}

const IS_CLOUD_MODE = detectCloudMode();
const ACTIVE_POLL_MS = IS_CLOUD_MODE ? CLOUD_POLL_MS : POLL_MS;

const $ = id => document.getElementById(id);

let demoMode = false;
let demoScenario = 'normal'; // 'normal' | 'heavy' | 'overload'
let demoTareOffset = 0;
let demoTick = 0;
let controllerOnline = false;
let sensorValid = false;
let lastSuccess = 0;
let lastValidSampleMs = 0;
let lastCloudRowKey = '';
let points = [];
let currentModeBannerState = '';
let pollInFlight = false;
let pollGeneration = 0;

async function fetchWithTimeout(url, options = {}, timeoutMs = FETCH_TIMEOUT_MS) {
  const controller = new AbortController();
  const timer = setTimeout(() => controller.abort(), timeoutMs);
  try {
    return await fetch(url, { ...options, signal: controller.signal });
  } finally {
    clearTimeout(timer);
  }
}

function normalizeTimestampMs(ts) {
  if (typeof ts === 'number' && Number.isFinite(ts) && ts > 1e12) return ts;
  return Date.now();
}

function setModeBanner(state, text) {
  if (currentModeBannerState === state && $('modeBannerText').textContent === text) return;
  currentModeBannerState = state;
  const banner = $('modeBanner');
  const controls = $('demoControls');
  banner.className = 'banner ' + (
    state === 'demo' ? 'banner-demo' :
    state === 'mock-blocked' ? 'banner-info' :
    state === 'live-ok' ? 'banner-safe' :
    'banner-idle'
  );
  $('modeBannerText').textContent = text;
  controls.style.display = state === 'demo' ? 'flex' : 'none';
}

function getThreshold() {
  const raw = Number($('thresholdInput').value);
  return Number.isFinite(raw) && raw > 0 ? raw : 1500;
}

function setActionNote(msg, cls = '') {
  const el = $('actionNote');
  el.textContent = msg || '';
  el.className = 'action-note' + (cls ? ' ' + cls : '');
}

function setTopStatus(mode) {
  const el = $('topStatus');
  el.classList.remove('online', 'demo');
  if (mode === 'online') {
    el.textContent = '● ONLINE';
    el.classList.add('online');
  } else if (mode === 'demo') {
    el.textContent = '● DEMO (SIMULATED)';
    el.classList.add('demo');
  } else {
    el.textContent = '● OFFLINE';
  }
}

function updateOverloadUI(strain) {
  const threshold = getThreshold();
  const absVal = Math.abs(strain);
  const hasReading = points.length > 0 && (demoMode || (controllerOnline && sensorValid));
  const isOverload = hasReading && absVal > threshold;
  const isOverRange = hasReading && absVal > 2000;

  $('gaugePanel').classList.toggle('overload-active', isOverload);
  $('strainValue').classList.toggle('overload', isOverload);
  $('strainUnit').classList.toggle('overload', isOverload);
  $('rangeFill').classList.toggle('overload', isOverload);
  $('gaugeArc').setAttribute('stroke', isOverload ? '#ff5a76' : '#16e6a5');
  $('overrangeTag').classList.toggle('show', isOverRange);

  const banner = $('overloadBanner');
  const textEl = $('overloadText');
  if (!hasReading) {
    banner.className = 'banner banner-idle';
    banner.setAttribute('role', 'status');
    textEl.textContent = `Safe strain monitor armed (±${threshold} με limit) — waiting for valid reading`;
  } else if (isOverload) {
    banner.className = 'banner banner-overload';
    banner.setAttribute('role', 'alert');
    textEl.textContent = `🚨 OVERLOAD / DANGER ALERT — |${strain.toFixed(3)}| με exceeds safe limit (±${threshold} με)!`;
  } else {
    banner.className = 'banner banner-safe';
    banner.setAttribute('role', 'status');
    textEl.textContent = `✓ SAFE RANGE — Strain |${strain.toFixed(3)}| με within ±${threshold} με limit`;
  }
}

function updateGauge(v) {
  const num = Number(v);
  const safeVal = Number.isFinite(num) ? num : 0;
  const clamped = Math.max(-2000, Math.min(2000, safeVal));
  $('strainValue').textContent = safeVal.toFixed(3);
  $('rangeFill').style.width = (((clamped + 2000) / 4000) * 100) + '%';

  const arc = $('gaugeArc');
  const totalLen = arc.getTotalLength ? arc.getTotalLength() : 596.9;
  const progress = (clamped + 2000) / 4000;
  arc.style.strokeDasharray = (totalLen * progress).toFixed(2) + ' ' + (totalLen + 50).toFixed(2);
  updateOverloadUI(safeVal);
}

function resetDisconnectedState(msg) {
  controllerOnline = false;
  sensorValid = false;
  setTopStatus('offline');
  $('tareBtn').disabled = true;
  $('controller').textContent = 'Offline';
  $('controller').className = 'tile-value bad';
  $('adcStatus').textContent = 'Offline';
  $('adcStatus').className = 'tile-value bad';
  $('wifi').textContent = 'Disconnected';
  $('wifi').className = 'bad';
  $('adc').textContent = '--';
  $('voltage').textContent = '-- V';
  $('sensorMsg').textContent = msg || 'Controller unreachable';
  $('sensorMsg').className = 'bad';
  $('graphStatus').textContent = points.length ? 'Connection lost (stale data)' : 'Waiting for data';
  $('graphStatus').className = points.length ? 'waiting err' : 'waiting';
  updateOverloadUI(0);
}

function generateLocalDemoSample() {
  demoTick += 1;
  const t = demoTick * 0.5;
  let baseStrain = 240 * Math.sin(t * 0.65) + 65 * Math.cos(t * 1.9);
  if (demoScenario === 'heavy') {
    baseStrain = 1120 + 180 * Math.sin(t * 0.8);
  } else if (demoScenario === 'overload') {
    baseStrain = 1720 + 140 * Math.sin(t * 1.1);
  }
  const strain = Number((baseStrain - demoTareOffset).toFixed(3));
  const voltage = Number((strain * 0.00018).toFixed(4));
  const rawAdc = Math.round(strain * 11.4);
  return {
    timestamp: Date.now(),
    valid: true,
    simulated: true,
    rawAdc,
    voltage,
    strainMicrostrain: strain,
    unit: 'με'
  };
}

function recordSample(sample, isDemo) {
  const isValid = sample.valid !== false && Number.isFinite(Number(sample.strainMicrostrain));
  const strain = isValid ? Number(sample.strainMicrostrain) : 0;
  const rawAdc = sample.rawAdc !== undefined && sample.rawAdc !== null && sample.rawAdc !== '' ? Number(sample.rawAdc) : '';
  const voltage = sample.voltage !== undefined && sample.voltage !== null && sample.voltage !== '' ? Number(sample.voltage) : '';
  const threshold = getThreshold();
  const absVal = Math.abs(strain);
  let status = 'NORMAL';
  if (!isValid) status = 'INVALID';
  else if (absVal > 2000) status = 'OVER_RANGE';
  else if (absVal > threshold) status = 'OVERLOAD';
  status = (isDemo ? 'DEMO_' : 'LIVE_') + status;

  points.push({
    t: normalizeTimestampMs(sample.timestamp),
    rawAdc,
    voltage,
    v: strain,
    valid: isValid,
    status
  });
  if (points.length > MAX_POINTS) points.shift();
}

async function pollLiveHardware(gen) {
  try {
    const [statusRes, dataRes] = await Promise.all([
      fetchWithTimeout(STATUS_URL, { cache: 'no-store' }),
      fetchWithTimeout(DATA_URL, { cache: 'no-store' })
    ]);
    if (gen !== pollGeneration || demoMode) return;
    if (!statusRes.ok) throw new Error('Status HTTP ' + statusRes.status);
    if (!dataRes.ok) throw new Error('Data HTTP ' + dataRes.status);

    const st = await statusRes.json();
    const d = await dataRes.json();
    if (gen !== pollGeneration || demoMode) return;

    // Never display simulated/mock server data as live hardware data
    if (st.simulated === true || d.simulated === true) {
      setModeBanner(
        'mock-blocked',
        'Mock development server detected. Simulated readings are blocked in Live Mode — toggle DEMO MODE above to test the UI.'
      );
      resetDisconnectedState('Mock server running — enable DEMO MODE to preview simulated data');
      $('rate').textContent = (st.refreshRate || POLL_MS) + ' ms';
      $('i2c').textContent = (st.adc && st.adc.i2cAddress) ? st.adc.i2cAddress + ' (Mock)' : '0x48 (Mock)';
      drawChart();
      return;
    }

    lastSuccess = Date.now();
    controllerOnline = st.controller === 'online';
    const adcPresent = Boolean(st.adc && st.adc.present);
    sensorValid = Boolean(st.sensor && st.sensor.valid) && d.valid === true && typeof d.strainMicrostrain === 'number';

    setTopStatus(controllerOnline ? 'online' : 'offline');
    $('controller').textContent = controllerOnline ? 'Online' : 'Offline';
    $('controller').className = 'tile-value ' + (controllerOnline ? 'good' : 'bad');

    $('adcStatus').textContent = adcPresent ? 'Online' : 'Offline';
    $('adcStatus').className = 'tile-value ' + (adcPresent ? 'good' : 'bad');

    $('wifi').textContent = st.wifi ? ('Connected' + (st.ip ? ' (' + st.ip + ')' : '')) : 'Disconnected';
    $('wifi').className = st.wifi ? 'good' : 'bad';
    $('i2c').textContent = (st.adc && st.adc.i2cAddress) ? st.adc.i2cAddress : '0x48 (Expected)';
    $('rate').textContent = (st.refreshRate || POLL_MS) + ' ms';

    $('tareBtn').disabled = !(controllerOnline && sensorValid);

    if (!sensorValid) {
      const reason = (d && d.message) || (st.sensor && st.sensor.message) || 'Sensor path not ready';
      const isStale = lastValidSampleMs > 0 && (Date.now() - lastValidSampleMs > STALE_AFTER_MS);
      setModeBanner('live-waiting', 'Live Hardware Connected — ' + reason);
      $('adc').textContent = (d && d.rawAdc !== undefined && d.rawAdc !== null) ? d.rawAdc : '--';
      $('voltage').textContent = (d && typeof d.voltage === 'number') ? d.voltage.toFixed(4) + ' V' : '-- V';
      $('sensorMsg').textContent = reason;
      $('sensorMsg').className = 'warn';
      $('graphStatus').textContent = isStale ? 'Stale data — sensor unverified' : 'No valid sensor signal';
      $('graphStatus').className = 'waiting warn';
      updateGauge(0);
      drawChart();
      return;
    }

    const sampleTimeMs = normalizeTimestampMs(d.timestamp);
    lastValidSampleMs = Date.now();
    setModeBanner('live-ok', 'Live Hardware Connected — Verified ESP8266 + ADS1115 stream');
    $('adc').textContent = d.rawAdc !== undefined && d.rawAdc !== null ? d.rawAdc : '--';
    $('voltage').textContent = typeof d.voltage === 'number' ? d.voltage.toFixed(4) + ' V' : '-- V';
    $('lastUpdate').textContent = new Date(sampleTimeMs).toLocaleTimeString();
    $('sensorMsg').textContent = 'Live signal verified';
    $('sensorMsg').className = 'good';
    $('graphStatus').textContent = 'Receiving live data';
    $('graphStatus').className = 'waiting ok';

    recordSample(d, false);
    updateGauge(d.strainMicrostrain);
    drawChart();
  } catch (err) {
    if (gen !== pollGeneration || demoMode) return;
    if (Date.now() - lastSuccess > 1500) {
      setModeBanner('live-waiting', 'Live Hardware Mode — waiting for ESP8266 controller at /api/status');
      resetDisconnectedState('Waiting for ESP8266 controller (' + err.message + ')');
      drawChart();
    }
  }
}

async function pollCloudHardware(gen) {
  try {
    const url = `${SUPABASE_URL}/rest/v1/strain_readings?select=*&order=created_at.desc&limit=1`;
    const res = await fetchWithTimeout(url, {
      cache: 'no-store',
      headers: {
        apikey: SUPABASE_PUBLISHABLE_KEY,
        Authorization: 'Bearer ' + SUPABASE_PUBLISHABLE_KEY
      }
    });
    if (gen !== pollGeneration || demoMode) return;
    if (!res.ok) throw new Error('Supabase HTTP ' + res.status);

    const rows = await res.json();
    if (gen !== pollGeneration || demoMode) return;

    if (!Array.isArray(rows) || rows.length === 0) {
      setModeBanner('live-waiting', 'Cloud Mode (Supabase) — waiting for ESP8266 telemetry');
      resetDisconnectedState('No readings in Supabase strain_readings yet');
      $('rate').textContent = CLOUD_POLL_MS + ' ms (Cloud)';
      $('i2c').textContent = '0x48 (Cloud)';
      drawChart();
      return;
    }

    const row = rows[0];
    const createdMs = row.created_at ? Date.parse(row.created_at) : NaN;
    const ageMs = Number.isFinite(createdMs) ? (Date.now() - createdMs) : Infinity;
    const isRecent = ageMs <= CLOUD_ONLINE_WINDOW_MS;

    lastSuccess = Date.now();
    controllerOnline = isRecent;
    const adcPresent = isRecent && Boolean(row.adc_present);
    sensorValid = isRecent && row.sensor_valid === true && typeof row.strain_microstrain === 'number';

    setTopStatus(controllerOnline ? 'online' : 'offline');
    $('controller').textContent = controllerOnline ? 'Online (Cloud)' : 'Offline (Stale)';
    $('controller').className = 'tile-value ' + (controllerOnline ? 'good' : 'bad');

    $('adcStatus').textContent = adcPresent ? 'Online' : 'Offline';
    $('adcStatus').className = 'tile-value ' + (adcPresent ? 'good' : 'bad');

    $('wifi').textContent = controllerOnline ? ('Cloud Sync' + (row.ip_address ? ' (' + row.ip_address + ')' : '')) : 'Offline / Stale';
    $('wifi').className = controllerOnline ? 'good' : 'bad';
    $('i2c').textContent = '0x48 (Cloud)';
    $('rate').textContent = CLOUD_POLL_MS + ' ms (Cloud)';
    $('lastUpdate').textContent = Number.isFinite(createdMs) ? new Date(createdMs).toLocaleTimeString() : '--';
    $('tareBtn').disabled = !(controllerOnline && sensorValid);

    if (!isRecent) {
      const staleSec = Number.isFinite(ageMs) ? Math.max(0, Math.round(ageMs / 1000)) : '?';
      setModeBanner('live-waiting', `Cloud Mode (Supabase) — ESP8266 offline (last seen ${staleSec}s ago)`);
      $('adc').textContent = '--';
      $('voltage').textContent = '-- V';
      $('sensorMsg').textContent = `Last cloud packet ${staleSec}s ago (> 6s timeout)`;
      $('sensorMsg').className = 'bad';
      $('graphStatus').textContent = points.length ? 'Cloud stream stale' : 'Waiting for data';
      $('graphStatus').className = points.length ? 'waiting err' : 'waiting';
      updateOverloadUI(0);
      drawChart();
      return;
    }

    if (!sensorValid) {
      const reason = row.status_message || 'Sensor signal path not verified';
      setModeBanner('live-waiting', 'Cloud Mode Connected — ' + reason);
      $('adc').textContent = (row.raw_adc !== null && row.raw_adc !== undefined) ? row.raw_adc : '--';
      $('voltage').textContent = (typeof row.voltage === 'number') ? row.voltage.toFixed(4) + ' V' : '-- V';
      $('sensorMsg').textContent = reason;
      $('sensorMsg').className = 'warn';
      $('graphStatus').textContent = 'No valid sensor signal';
      $('graphStatus').className = 'waiting warn';
      updateGauge(0);
      drawChart();
      return;
    }

    lastValidSampleMs = Date.now();
    setModeBanner('live-ok', 'Cloud Mode Connected — Live ESP8266 Supabase stream');
    $('adc').textContent = (row.raw_adc !== null && row.raw_adc !== undefined) ? row.raw_adc : '--';
    $('voltage').textContent = (typeof row.voltage === 'number') ? row.voltage.toFixed(4) + ' V' : '-- V';
    $('sensorMsg').textContent = row.status_message || 'Live cloud signal verified';
    $('sensorMsg').className = 'good';
    $('graphStatus').textContent = 'Receiving cloud data';
    $('graphStatus').className = 'waiting ok';

    const rowKey = String(row.id ?? row.created_at ?? '');
    if (rowKey !== lastCloudRowKey) {
      lastCloudRowKey = rowKey;
      recordSample({
        timestamp: createdMs,
        valid: true,
        rawAdc: row.raw_adc,
        voltage: row.voltage,
        strainMicrostrain: row.strain_microstrain
      }, false);
    }
    updateGauge(row.strain_microstrain);
    drawChart();
  } catch (err) {
    if (gen !== pollGeneration || demoMode) return;
    setModeBanner('live-waiting', 'Cloud Mode (Supabase) — connection error');
    resetDisconnectedState('Supabase error: ' + err.message);
    drawChart();
  }
}

async function pollDemoMode(gen) {
  setModeBanner('demo', '⚠ DEMO MODE ACTIVE — SIMULATED DATA (NOT LIVE HARDWARE)');
  let d = null;
  let viaServer = false;
  if (!IS_CLOUD_MODE) {
    try {
      const res = await fetchWithTimeout(`${DATA_URL}?demo=1&scenario=${encodeURIComponent(demoScenario)}`, { cache: 'no-store' });
      if (gen !== pollGeneration || !demoMode) return;
      if (res.ok) {
        const json = await res.json();
        if (json && typeof json.strainMicrostrain === 'number') {
          d = json;
          viaServer = true;
        }
      }
    } catch (_) {
      // Fallback to in-browser simulation if opened via file:// or server is stopped
    }
  }
  if (gen !== pollGeneration || !demoMode) return;
  if (!d) d = generateLocalDemoSample();

  lastSuccess = Date.now();
  controllerOnline = true;
  sensorValid = true;
  setTopStatus('demo');
  $('tareBtn').disabled = false;

  $('controller').textContent = 'Simulated';
  $('controller').className = 'tile-value warn';
  $('adcStatus').textContent = 'Simulated';
  $('adcStatus').className = 'tile-value warn';
  $('wifi').textContent = viaServer ? 'Local Dev Server (Mock)' : 'Browser Simulator';
  $('wifi').className = 'warn';
  $('i2c').textContent = '0x48 (Simulated)';
  $('rate').textContent = ACTIVE_POLL_MS + ' ms';
  $('adc').textContent = d.rawAdc;
  $('voltage').textContent = Number(d.voltage).toFixed(4) + ' V';
  $('lastUpdate').textContent = new Date(normalizeTimestampMs(d.timestamp)).toLocaleTimeString();
  $('sensorMsg').textContent = 'DEMO DATA — NOT LIVE HARDWARE';
  $('sensorMsg').className = 'warn';
  $('graphStatus').textContent = 'Simulated stream';
  $('graphStatus').className = 'waiting warn';

  recordSample(d, true);
  updateGauge(d.strainMicrostrain);
  drawChart();
}

async function pollTick(force = false) {
  if (pollInFlight && !force) return;
  const gen = pollGeneration;
  pollInFlight = true;
  try {
    if (demoMode) {
      await pollDemoMode(gen);
    } else if (IS_CLOUD_MODE) {
      await pollCloudHardware(gen);
    } else {
      await pollLiveHardware(gen);
    }
  } finally {
    if (gen === pollGeneration) {
      pollInFlight = false;
    }
  }
}

async function performTare() {
  if (!demoMode && !(controllerOnline && sensorValid)) {
    setActionNote('Tare rejected: controller or sensor path is offline/unverified.', 'err');
    return;
  }

  $('tareBtn').disabled = true;
  setActionNote('Sending tare command...', '');

  try {
    if (demoMode) {
      let ack = false;
      if (!IS_CLOUD_MODE) {
        try {
          const res = await fetchWithTimeout(`${TARE_URL}?demo=1`, { method: 'POST' });
          if (res.ok) {
            const json = await res.json();
            if (json && json.ok) ack = true;
          }
        } catch (_) {
          // Local browser simulator fallback
        }
      }
      if (!ack) {
        const lastRaw = points.length ? points[points.length - 1].v : 0;
        demoTareOffset += lastRaw;
      }
      await pollDemoMode(pollGeneration);
      $('tareBtn').textContent = '✓  ZERO SET';
      setActionNote('Demo tare acknowledged (simulated offset zeroed).', 'ok');
      setTimeout(() => { $('tareBtn').textContent = '⟳  ZERO / TARE'; }, 1300);
      return;
    }

    if (IS_CLOUD_MODE) {
      const res = await fetchWithTimeout(`${SUPABASE_URL}/rest/v1/device_control?id=eq.1`, {
        method: 'PATCH',
        headers: {
          apikey: SUPABASE_PUBLISHABLE_KEY,
          Authorization: 'Bearer ' + SUPABASE_PUBLISHABLE_KEY,
          'Content-Type': 'application/json',
          Prefer: 'return=minimal'
        },
        body: JSON.stringify({ tare_requested: true })
      });
      if (!res.ok) throw new Error('Supabase HTTP ' + res.status);
      $('tareBtn').textContent = '✓  TARE QUEUED';
      setActionNote('Cloud tare request sent to Supabase (waiting for ESP8266 sync).', 'ok');
      setTimeout(() => { $('tareBtn').textContent = '⟳  ZERO / TARE'; }, 1300);
      return;
    }

    const res = await fetchWithTimeout(TARE_URL, { method: 'POST' });
    const json = await res.json().catch(() => ({}));
    if (!res.ok || !json.ok) {
      throw new Error(json.message || ('HTTP ' + res.status));
    }
    await pollLiveHardware(pollGeneration);
    $('tareBtn').textContent = '✓  ZERO SET';
    setActionNote(json.message || 'Zero / tare acknowledged by controller.', 'ok');
    setTimeout(() => { $('tareBtn').textContent = '⟳  ZERO / TARE'; }, 1300);
  } catch (err) {
    setActionNote('Tare failed: ' + err.message, 'err');
  } finally {
    $('tareBtn').disabled = demoMode ? false : !(controllerOnline && sensorValid);
  }
}

function csvEscape(val) {
  const s = val === null || val === undefined ? '' : String(val);
  if (/[",\r\n]/.test(s)) return '"' + s.replace(/"/g, '""') + '"';
  return s;
}

function saveCsv() {
  if (!points.length) {
    setActionNote('No readings available in buffer to export yet.', 'err');
    return;
  }
  const rows = ['timestamp,rawAdc,voltage,strainMicrostrain,status'];
  points.forEach(p => {
    rows.push([
      csvEscape(new Date(p.t).toISOString()),
      csvEscape(p.rawAdc === '' || !Number.isFinite(p.rawAdc) ? 'MISSING' : p.rawAdc),
      csvEscape(typeof p.voltage === 'number' && Number.isFinite(p.voltage) ? p.voltage.toFixed(4) : 'MISSING'),
      csvEscape(p.valid ? Number(p.v).toFixed(3) : 'INVALID'),
      csvEscape(p.status)
    ].join(','));
  });
  const blob = new Blob([rows.join('\n')], { type: 'text/csv;charset=utf-8;' });
  const url = URL.createObjectURL(blob);
  const a = document.createElement('a');
  const stamp = new Date().toISOString().replace(/[:.]/g, '-');
  a.href = url;
  a.download = `strain_readings_${stamp}.csv`;
  a.click();
  URL.revokeObjectURL(url);
  setActionNote(`Exported ${points.length} sample(s) to CSV.`, 'ok');
}

function drawChart() {
  const c = $('chart');
  const ctx = c.getContext('2d');
  const w = c.width;
  const h = c.height;
  ctx.clearRect(0, 0, w, h);

  const left = 68, right = 18, top = 18, bottom = 44;
  const pw = w - left - right;
  const ph = h - top - bottom;
  const threshold = getThreshold();

  ctx.font = '15px Arial';
  ctx.lineWidth = 1;
  ctx.strokeStyle = '#38536b';
  ctx.fillStyle = '#c4d4e4';

  for (let i = 0; i <= 4; i++) {
    const y = top + (ph * i) / 4;
    ctx.beginPath();
    ctx.setLineDash([5, 6]);
    ctx.moveTo(left, y);
    ctx.lineTo(w - right, y);
    ctx.stroke();
    ctx.setLineDash([]);
    ctx.textAlign = 'right';
    ctx.fillText(String(2000 - i * 1000), left - 12, y + 5);
  }

  // Draw threshold limit lines (+threshold and -threshold) if within ±2000
  [threshold, -threshold].forEach(limit => {
    if (Math.abs(limit) <= 2000) {
      const ly = top + ((2000 - limit) / 4000) * ph;
      ctx.beginPath();
      ctx.strokeStyle = 'rgba(255, 90, 118, 0.55)';
      ctx.setLineDash([7, 5]);
      ctx.moveTo(left, ly);
      ctx.lineTo(w - right, ly);
      ctx.stroke();
      ctx.setLineDash([]);
    }
  });

  ctx.beginPath();
  ctx.strokeStyle = '#e1eaf4';
  ctx.lineWidth = 2;
  ctx.moveTo(left, top);
  ctx.lineTo(left, top + ph);
  ctx.lineTo(w - right, top + ph);
  ctx.stroke();

  ctx.fillStyle = '#c4d4e4';
  ctx.textAlign = 'center';
  for (let i = 0; i <= 6; i++) {
    ctx.fillText(String(i * 10), left + (pw * i) / 6, h - 16);
  }
  ctx.fillStyle = '#a9bdd2';
  ctx.fillText('Time (s)', left + pw / 2, h - 2);

  if (points.length < 1) {
    ctx.font = 'bold 24px Arial';
    ctx.fillStyle = '#9fb1c4';
    ctx.fillText('Waiting for data / No sensor data', left + pw / 2, top + ph / 2);
    return;
  }

  const end = Math.max(Date.now(), points[points.length - 1].t);
  const start = Math.min(points[0].t, end - WINDOW_MS);
  const span = Math.max(WINDOW_MS, end - start);

  ctx.beginPath();
  ctx.strokeStyle = demoMode ? '#ffb84d' : '#16e6a5';
  ctx.lineWidth = 3;
  points.forEach((p, i) => {
    const x = left + ((p.t - start) / span) * pw;
    const clampedY = Math.max(-2000, Math.min(2000, p.v));
    const y = top + ((2000 - clampedY) / 4000) * ph;
    if (i === 0) ctx.moveTo(x, y);
    else ctx.lineTo(x, y);
  });
  ctx.stroke();
}

$('demoToggle').addEventListener('change', e => {
  demoMode = e.target.checked;
  pollGeneration += 1;
  pollInFlight = false;
  $('demoToggleLabel').classList.toggle('active', demoMode);
  points = [];
  demoTareOffset = 0;
  demoTick = 0;
  lastValidSampleMs = 0;
  lastCloudRowKey = '';
  setActionNote(demoMode ? 'Demo Mode enabled (simulated data — not live hardware).' : 'Returned to Live Hardware Mode.');
  if (demoMode) {
    setModeBanner('demo', '⚠ DEMO MODE ACTIVE — SIMULATED DATA (NOT LIVE HARDWARE)');
  } else {
    setModeBanner(
      'live-waiting',
      IS_CLOUD_MODE
        ? 'Cloud Mode (Supabase) — connecting to strain_readings'
        : 'Live Hardware Mode — waiting for ESP8266 controller at /api/status'
    );
    updateGauge(0);
  }
  drawChart();
  pollTick(true);
});

$('demoNormalBtn').addEventListener('click', () => { demoScenario = 'normal'; pollTick(true); });
$('demoHeavyBtn').addEventListener('click', () => { demoScenario = 'heavy'; pollTick(true); });
$('demoOverloadBtn').addEventListener('click', () => { demoScenario = 'overload'; pollTick(true); });
$('thresholdInput').addEventListener('input', () => {
  updateOverloadUI(points.length ? points[points.length - 1].v : 0);
  drawChart();
});
$('tareBtn').addEventListener('click', performTare);
$('refreshBtn').addEventListener('click', () => pollTick(true));
$('saveBtn').addEventListener('click', saveCsv);

if (IS_CLOUD_MODE) {
  setModeBanner('live-waiting', 'Cloud Mode (Supabase) — connecting to strain_readings');
  $('rate').textContent = CLOUD_POLL_MS + ' ms (Cloud)';
  $('i2c').textContent = '0x48 (Cloud)';
}
drawChart();
pollTick();
setInterval(pollTick, ACTIVE_POLL_MS);
</script>
</body>
</html>

)RAW_HTML";
