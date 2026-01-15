// File: src/web_ui.cpp
#include "web_ui.h"
#include "config.h"

#ifdef ENABLE_HIL
#include "sensor_input/sim_sensor_input.h"
#endif

WebUI::WebUI() {}

#ifdef ENABLE_HIL
void WebUI::begin(AppState* st, SimSensorInput* sim) {
  st_ = st;
  sim_ = sim;

  WiFi.mode(WIFI_AP);
  WiFi.softAP(WIFI_SSID, WIFI_PASS);

  setupRoutes();
  server_.begin();
}
#else
void WebUI::begin(AppState* st) {
  st_ = st;

  WiFi.mode(WIFI_AP);
  WiFi.softAP(WIFI_SSID, WIFI_PASS);

  setupRoutes();
  server_.begin();
}
#endif

void WebUI::loop() { server_.handleClient(); }

void WebUI::setupRoutes() {
  server_.on("/", [this]() { handleRoot(); });
  server_.on("/api/state", [this]() { handleApiState(); });
  server_.on("/set_energy", [this]() { handleSetEnergy(); });
  server_.on("/set_mode", [this]() { handleSetMode(); });
  server_.on("/reset_config", [this]() { handleResetConfig(); });
  server_.on("/set_layout", [this]() { handleSetLayout(); });

#ifdef ENABLE_HIL
  server_.on("/sim", [this]() { handleSimPage(); });
  server_.on("/sim/start", [this]() { handleSimStart(); });
  server_.on("/sim/stop", [this]() { handleSimStop(); });
  server_.on("/sim/step", [this]() { handleSimStep(); });
#endif
}

String WebUI::renderDashboardHtml(bool showHil) {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Solar Cleaning Dashboard</title>
<style>
:root{ --primary:#0d47a1; --primary2:#1565c0; --card:#ffffff; }
body{ margin:0; font-family:Segoe UI,Roboto,Arial; background:linear-gradient(135deg,var(--primary),var(--primary2)); }
.container{ padding:20px; max-width:460px; margin:auto; }
.header{ color:#fff; text-align:center; margin-bottom:16px; }
.card{ background:var(--card); border-radius:18px; padding:20px; box-shadow:0 10px 28px rgba(0,0,0,0.25); }
.status{ display:flex; align-items:center; gap:10px; margin-bottom:10px; }
.status-dot{ width:14px; height:14px; border-radius:50%; }
.blink{ animation: blink 1s infinite; }
@keyframes blink{ 0%,50%{opacity:1} 51%,100%{opacity:0.3} }
.progress-bar{ width:100%; height:14px; background:#e0e0e0; border-radius:10px; overflow:hidden; margin-bottom:10px; }
.progress-fill{ height:100%; width:0%; background:linear-gradient(90deg,var(--primary),var(--primary2)); transition:width .4s; }
.mode{ display:flex; gap:10px; margin-bottom:14px; }
.mode button{ flex:1; padding:10px; border-radius:12px; border:none; background:#e3eaf3; color:#0d47a1; font-weight:600; }
.mode button.active{ background:var(--primary); color:#fff; }
.grid{ display:grid; grid-template-columns:1fr 1fr; gap:14px; }
.kpi{ background:#f6f8fb; border-radius:14px; padding:14px; text-align:center; }
.kpi span{ font-size:12px; }
.kpi div{ font-size:26px; font-weight:700; color:var(--primary); }
input{ width:100%; padding:11px; border-radius:10px; border:1px solid #ccc; font-size:14px; margin-top:6px; }
button.primary{ width:100%; padding:12px; margin-top:12px; border-radius:12px; border:none; background:var(--primary); color:#fff; font-weight:600; }
button.danger{ width:100%; padding:12px; margin-top:8px; border-radius:12px; border:none; background:#c62828; color:#fff; font-weight:600; }
a.hil-link{ display:block; text-align:center; margin-top:10px; color:#0d47a1; text-decoration:none; font-weight:600; }
a.hil-link:hover{ text-decoration:underline; }
.smallNote{ margin-top:10px; font-size:12px; color:#666; }

.monitor{
  margin-top:12px;
  background:#0b1220;
  border-radius:14px;
  padding:12px;
}
.monitorHead{
  display:flex;
  justify-content:space-between;
  align-items:center;
  color:#c7d2fe;
  margin-bottom:10px;
  font-weight:700;
}
.panelMonitor{
  width:100%;
  height:260px;              /* FIX ขนาดจอ monitor */
  background:#0f172a;
  border-radius:12px;
  padding:10px;
  box-sizing:border-box;
  display:grid;
  gap:8px;
  align-content:start;
  justify-content:start;
  overflow:hidden;
}
.panelCell{
  border:1px solid rgba(255,255,255,0.12);
  border-radius:8px;
  background:rgba(255,255,255,0.06);
  display:flex;
  align-items:center;
  justify-content:center;
  font-size:10px;
  color:rgba(255,255,255,0.6);
  user-select:none;
}
.panelCell.done{
  background:#2e7d32;
  border-color:#2e7d32;
  color:#fff;
}
.row2{
  display:flex;
  gap:10px;
  margin-top:10px;
}
.row2 input{ margin-top:0; }
.smallLabel{
  display:block;
  margin-top:12px;
  font-size:12px;
  color:#333;
  font-weight:600;
}
</style>
</head>

<body>
<div class="container">
  <div class="header">
    <h2>Solar Panel Cleaning</h2>
    <div>Realtime Monitoring Dashboard</div>
  </div>

  <div class="card">
    <div class="status">
      <div id="dot" class="status-dot"></div>
      <b id="statusText">-</b>
    </div>

    <div class="progress-bar">
      <div id="progressFill" class="progress-fill"></div>
    </div>

    <div class="monitor">
      <div class="monitorHead">
        <div>Monitor</div>
        <div id="progressText">0/0</div>
      </div>
      <div id="panelMonitor" class="panelMonitor"></div>
    </div>

    <span class="smallLabel">Layout (Vertical x Horizontal)</span>
    <div class="row2">
      <input id="rows" type="number" placeholder="Vertical (rows)">
      <input id="cols" type="number" placeholder="Horizontal (cols)">
    </div>
    <input id="totalPanels" type="number" placeholder="Total panels" readonly>

    <div class="mode">
      <button id="btnV" onclick="setMode('vertical')">Vertical</button>
      <button id="btnH" onclick="setMode('horizontal')">Horizontal</button>
    </div>

    <div class="grid">
      <div class="kpi"><span>Cleaned</span><div id="cleaned">-</div></div>
      <div class="kpi"><span>Remaining</span><div id="remaining">-</div></div>
      <div class="kpi"><span>Distance</span><div id="distance">-</div></div>
      <div class="kpi"><span>Energy</span><div id="energy">-</div></div>
    </div>

    <input id="power" type="number" value="650" placeholder="Power per panel (W)">

    <button class="primary" onclick="applyEnergy()">Apply</button>
    <button class="danger" onclick="resetAll()">Reset</button>

    <div id="hilSlot"></div>
  </div>
</div>

<script>
const el = (id)=>document.getElementById(id);

// ---- Layout anti-reset flags (FIX) ----
let layoutDirty = false;
let lastLayoutKey = "";

function previewTotal(){
  const r = Number(el('rows')?.value || 0);
  const c = Number(el('cols')?.value || 0);
  if (el('totalPanels')) el('totalPanels').value = r * c;
}

window.addEventListener('load', ()=>{
  const r = el('rows');
  const c = el('cols');
  if (r) r.addEventListener('input', ()=>{ layoutDirty = true; previewTotal(); });
  if (c) c.addEventListener('input', ()=>{ layoutDirty = true; previewTotal(); });
});

// ---- existing actions ----
function setMode(m){ fetch('/set_mode?mode='+m).then(update); }

function applyEnergy(){
  const rows = Number(el('rows').value || 0);
  const cols = Number(el('cols').value || 0);
  const total = rows * cols;

  el('totalPanels').value = total;

  // user pressed Apply => allow update() to sync from server again
  layoutDirty = false;

  fetch(`/set_layout?rows=${rows}&cols=${cols}`).then(update);
  fetch(`/set_energy?power=${el('power').value}&total=${total}`).then(update);
}

function resetAll(){ fetch('/reset_config').then(()=>{ layoutDirty=false; update(); }); }

function update(){
 fetch('/api/state').then(r=>r.json()).then(d=>{
  el('cleaned').textContent = d.array_cnt;
  el('remaining').textContent = d.remaining_panels;
  el('distance').textContent = Number(d.distance_m).toFixed(2)+" m";
  el('energy').textContent = (Number(d.energy_wh)/1000).toFixed(2)+" kWh";

  el('btnV').classList.toggle('active', d.config_mode==='VERTICAL');
  el('btnH').classList.toggle('active', d.config_mode==='HORIZONTAL');

  let total = Number(d.remaining_panels) + Number(d.array_cnt);
  let percent = total>0 ? (Number(d.array_cnt)/total*100):0;
  el('progressFill').style.width = percent.toFixed(1) + "%";

  const dot = el('dot');
  const txt = el('statusText');
  dot.className='status-dot';

  if(d.status==='STOP'){
    dot.style.background='#d32f2f'; txt.textContent='STOP';
  } else if(d.status==='FORWARD'){
    dot.style.background='#2e7d32'; dot.classList.add('blink'); txt.textContent='FORWARD';
  } else if(d.status==='BACKWARD'){
    dot.style.background='#1565c0'; dot.classList.add('blink'); txt.textContent='BACKWARD';
  } else if(d.status==='WAIT'){
    dot.style.background='#f9a825'; dot.classList.add('blink'); txt.textContent='WAIT';
  } else {
    dot.style.background='#616161'; txt.textContent=(d.status || '-');
  }

  // ===== Monitor (Panel Grid) =====
  const rows = Number(d.rows || 0);
  const cols = Number(d.cols || 0);
  const totalPanels = rows * cols;

  // sync inputs ONLY when user is not typing (FIX)
  if (!layoutDirty) {
    const rowsEl = el('rows');
    const colsEl = el('cols');
    if (rowsEl) rowsEl.value = rows;
    if (colsEl) colsEl.value = cols;
  }

  if (el('totalPanels')) el('totalPanels').value = totalPanels;
  if (el('progressText')) el('progressText').textContent = `${d.array_cnt}/${totalPanels}`;

  // rebuild grid when layout changed
  const key = `${rows}x${cols}`;
  if (key !== lastLayoutKey) {
    buildGrid(rows, cols);
    lastLayoutKey = key;
  }

  // paint cells based on cleaned count and mode
  paintGrid(Number(d.array_cnt || 0), rows, cols, d.config_mode);
  // ===== End Monitor =====
 });
}

// ---- sequencing logic ----
function seqToCell(i, rows, cols, mode){
  if(rows<=0 || cols<=0) return null;

  if(mode === 'VERTICAL'){
    const colFromRight = Math.floor(i / rows);
    const posInCol = i % rows;
    const c = (cols - 1) - colFromRight;
    if(c < 0) return null;

    // even colFromRight: go UP (bottom->top), odd: go DOWN (top->bottom)
    const r = (colFromRight % 2 === 0)
      ? (rows - 1 - posInCol)
      : (posInCol);

    return {r, c};
  }

  // HORIZONTAL: go RIGHT (left->right) on bottom row, then go UP, then go LEFT, ...
  const rowFromBottom = Math.floor(i / cols);
  const posInRow = i % cols;
  const r = (rows - 1) - rowFromBottom;
  if(r < 0) return null;

  const c = (rowFromBottom % 2 === 0)
    ? posInRow
    : (cols - 1 - posInRow);

  return {r, c};
}

function buildGrid(rows, cols){
  const m = el('panelMonitor');
  if (!m) return;

  m.innerHTML = "";
  if(rows<=0 || cols<=0) return;

  // compute square size to fit fixed monitor box
  const w = m.clientWidth - 20;
  const h = m.clientHeight - 20;
  const cell = Math.max(12, Math.floor(Math.min(w/cols, h/rows) - 8));

  m.style.gridTemplateColumns = `repeat(${cols}, ${cell}px)`;
  m.style.gridTemplateRows = `repeat(${rows}, ${cell}px)`;

  for(let r=0; r<rows; r++){
    for(let c=0; c<cols; c++){
      const d = document.createElement('div');
      d.className = 'panelCell';
      d.id = `cell-${r}-${c}`;
      m.appendChild(d);
    }
  }
}

function paintGrid(cleaned, rows, cols, mode){
  if(rows<=0 || cols<=0) return;

  const total = rows*cols;
  const max = Math.min(cleaned, total);

  // reset all
  for(let r=0; r<rows; r++){
    for(let c=0; c<cols; c++){
      const cell = document.getElementById(`cell-${r}-${c}`);
      if(cell) cell.classList.remove('done');
    }
  }

  // mark done by sequence
  for(let i=0; i<max; i++){
    const rc = seqToCell(i, rows, cols, mode);
    if(!rc) break;
    const cell = document.getElementById(`cell-${rc.r}-${rc.c}`);
    if(cell) cell.classList.add('done');
  }
}

__HIL_JS__

setInterval(update,1000); update();
</script>
</body>
</html>
)rawliteral";

  if (showHil) {
    html.replace("<div id=\"hilSlot\"></div>",
R"rawliteral(
  <div style="margin-top:14px;padding-top:12px;border-top:1px solid #e6e6e6">
    <div style="font-weight:700;color:#0d47a1;margin-bottom:8px">HIL Simulation</div>

    <div style="display:flex;gap:10px;margin-bottom:10px">
      <button class="primary" style="flex:1;margin-top:0" onclick="simArm('fwd')">Arm FWD</button>
      <button class="primary" style="flex:1;margin-top:0" onclick="simArm('bwd')">Arm BWD</button>
    </div>

    <div style="display:flex;gap:10px">
      <input id="simSteps" type="number" value="10" placeholder="Steps">
      <input id="simInterval" type="number" value="800" placeholder="Interval(ms)">
    </div>

    <div style="display:flex;gap:10px;margin-top:10px">
      <button class="primary" style="flex:1;margin-top:0" onclick="simStart()">Start</button>
      <button class="danger"  style="flex:1;margin-top:0" onclick="simStop()">Stop</button>
    </div>

    <div style="display:flex;gap:10px;margin-top:10px">
      <button class="primary" style="flex:1;margin-top:0;background:#455a64" onclick="simStep()">Step Once</button>
      <a class="hil-link" style="flex:1;margin-top:6px" href="/">Back to Dashboard</a>
    </div>

    <div id="simMsg" class="smallNote"></div>
  </div>
)rawliteral");

    html.replace("__HIL_JS__", R"rawliteral(
let simDir = 'fwd';
let simArmed = false;

function simArm(dir){
  simDir = dir;
  simArmed = true;
  const steps = Number((el('simSteps')?.value) || 10);
  const interval = Number((el('simInterval')?.value) || 800);
  const msg = el('simMsg');
  if(msg) msg.textContent = `Armed: ${simDir.toUpperCase()} | steps=${steps} | interval=${interval}ms (Press Start)`;
}

function simStart(){
  const msg = el('simMsg');
  if(!simArmed){
    if(msg) msg.textContent = 'Please Arm first (Arm FWD / Arm BWD).';
    return;
  }
  const steps = Number((el('simSteps')?.value) || 10);
  const interval = Number((el('simInterval')?.value) || 800);
  fetch(`/sim/start?dir=${simDir}&steps=${steps}&interval=${interval}`)
    .then(r=>r.text())
    .then(t=>{ if(msg) msg.textContent='Started: '+t; });
}

function simStop(){
  const msg = el('simMsg');
  fetch('/sim/stop')
    .then(r=>r.text())
    .then(t=>{ if(msg) msg.textContent='Stopped: '+t; });
}

function simStep(){
  const msg = el('simMsg');
  if(!simArmed){
    if(msg) msg.textContent = 'Please Arm first (Arm FWD / Arm BWD).';
    return;
  }
  fetch(`/sim/step?dir=${simDir}`)
    .then(r=>r.text())
    .then(t=>{ if(msg) msg.textContent='Step: '+t; });
}
)rawliteral");
  } else {
    html.replace("<div id=\"hilSlot\"></div>", "");
    html.replace("__HIL_JS__", "");
  }

  return html;
}

void WebUI::handleRoot() {
#ifdef ENABLE_HIL
  // / = production-like: force stop sim to return to GPIO source
  if (sim_) sim_->stop();
#endif
  server_.send(200, "text/html", renderDashboardHtml(false));
}

#ifdef ENABLE_HIL
void WebUI::handleSimPage() {
  server_.send(200, "text/html", renderDashboardHtml(true));
}
#endif

void WebUI::handleApiState() {
  float dist = calculateDistance(st_->counter, st_->currentPanelLength);
  float energyWh = calculateEnergyWh(st_->counter, st_->panelPowerW);
  long remaining = (st_->totalPanels > st_->counter) ? (st_->totalPanels - st_->counter) : 0;

  String status = computeStatusText(st_->stepState, st_->currentDirection);

  String json = "{";
  json += "\"array_cnt\":" + String(st_->counter) + ",";
  json += "\"remaining_panels\":" + String(remaining) + ",";
  json += "\"distance_m\":" + String(dist, 2) + ",";
  json += "\"energy_wh\":" + String(energyWh, 1) + ",";
  json += "\"config_mode\":\"" + configToString(st_->currentConfigMode) + "\",";
  json += "\"status\":\"" + status + "\"";
  json += ",\"rows\":" + String(st_->panelRows);
  json += ",\"cols\":" + String(st_->panelCols);
  json += "}";

  server_.send(200, "application/json", json);
}

void WebUI::handleSetMode() {
  String m = server_.arg("mode");
  if (m == "vertical") {
    st_->currentConfigMode = MODE_VERTICAL;
    st_->currentPanelLength = PANEL_LENGTH_VERTICAL;
  } else if (m == "horizontal") {
    st_->currentConfigMode = MODE_HORIZONTAL;
    st_->currentPanelLength = PANEL_LENGTH_HORIZONTAL;
  }
  server_.send(200, "text/plain", "OK");
}

void WebUI::handleSetEnergy() {
  if (server_.hasArg("power")) st_->panelPowerW = server_.arg("power").toFloat();

  // FIX: don't let totalPanels be overwritten by 0
  if (server_.hasArg("total")) {
    long t = server_.arg("total").toInt();
    if (t > 0) st_->totalPanels = t;
  }

  server_.send(200, "text/plain", "OK");
}

void WebUI::handleResetConfig() {
  st_->counter = 0;
  st_->panelPowerW = 650;
  st_->totalPanels = 0;
  st_->currentDirection = DIR_STOP;
  st_->stepState = STEP_IDLE;
  st_->panelRows = 0;
  st_->panelCols = 0;

  unsigned long now = millis();
  st_->lastActivityTime = now;
  st_->stepStartTime    = now;

  server_.send(200, "text/plain", "OK");
}

void WebUI::handleSetLayout() {
  if (server_.hasArg("rows")) st_->panelRows = server_.arg("rows").toInt();
  if (server_.hasArg("cols")) st_->panelCols = server_.arg("cols").toInt();

  if (st_->panelRows < 0) st_->panelRows = 0;
  if (st_->panelCols < 0) st_->panelCols = 0;

  long total = (long)st_->panelRows * (long)st_->panelCols;
  st_->totalPanels = total;

  st_->counter = clampCounter(st_->counter, st_->totalPanels);

  server_.send(200, "text/plain", "OK");
}

#ifdef ENABLE_HIL
void WebUI::handleSimStart() {
  String dir = server_.arg("dir"); // fwd|bwd
  int steps = server_.hasArg("steps") ? server_.arg("steps").toInt() : 10;
  int interval = server_.hasArg("interval") ? server_.arg("interval").toInt() : 800;

  if (steps < 1) steps = 1;
  if (interval < 50) interval = 50;

  if (!sim_) { server_.send(500, "text/plain", "SIM_NOT_READY"); return; }

  if (dir == "bwd") sim_->startBackward(steps, (unsigned long)interval);
  else              sim_->startForward(steps, (unsigned long)interval);

  server_.send(200, "text/plain", "OK");
}

void WebUI::handleSimStop() {
  if (!sim_) { server_.send(500, "text/plain", "SIM_NOT_READY"); return; }
  sim_->stop();
  server_.send(200, "text/plain", "OK");
}

void WebUI::handleSimStep() {
  if (!sim_) { server_.send(500, "text/plain", "SIM_NOT_READY"); return; }
  String dir = server_.arg("dir");
  if (dir == "bwd") sim_->stepOnceBackward();
  else              sim_->stepOnceForward();
  server_.send(200, "text/plain", "OK");
}
#endif
