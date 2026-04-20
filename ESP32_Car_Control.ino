#include <WiFi.h>

const char* ssid = "ESP32_CAR";
const char* password = "12345678";

WiFiServer server(80);

// Motor pins
#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14
#define ENA 32
#define ENB 33

const int pwmFreq = 18000;
const int pwmResolution = 8;

int speedValue = 255;
String currentMove = "S";

void setSpeed(int spd) {
  speedValue = constrain(spd, 120, 255);
  ledcWrite(ENA, speedValue);
  ledcWrite(ENB, speedValue);
}

void restoreFullSpeed() {
  ledcWrite(ENA, speedValue);
  ledcWrite(ENB, speedValue);
}

void setMotorRaw(bool a1, bool a2, bool b1, bool b2) {
  digitalWrite(IN1, a1);
  digitalWrite(IN2, a2);
  digitalWrite(IN3, b1);
  digitalWrite(IN4, b2);
}

void stopCar() {
  setMotorRaw(LOW, LOW, LOW, LOW);
  restoreFullSpeed();
  currentMove = "S";
}

void forward() {
  restoreFullSpeed();
  setMotorRaw(HIGH, LOW, HIGH, LOW);
  currentMove = "F";
}

void backward() {
  restoreFullSpeed();
  setMotorRaw(LOW, HIGH, LOW, HIGH);
  currentMove = "B";
}

void left() {
  restoreFullSpeed();
  setMotorRaw(LOW, HIGH, HIGH, LOW);
  currentMove = "L";
}

void right() {
  restoreFullSpeed();
  setMotorRaw(HIGH, LOW, LOW, HIGH);
  currentMove = "R";
}

void forwardLeft() {
  setMotorRaw(HIGH, LOW, HIGH, LOW);
  ledcWrite(ENA, speedValue / 2);
  ledcWrite(ENB, speedValue);
  currentMove = "FL";
}

void forwardRight() {
  setMotorRaw(HIGH, LOW, HIGH, LOW);
  ledcWrite(ENA, speedValue);
  ledcWrite(ENB, speedValue / 2);
  currentMove = "FR";
}

void backwardLeft() {
  setMotorRaw(LOW, HIGH, LOW, HIGH);
  ledcWrite(ENA, speedValue / 2);
  ledcWrite(ENB, speedValue);
  currentMove = "BL";
}

void backwardRight() {
  setMotorRaw(LOW, HIGH, LOW, HIGH);
  ledcWrite(ENA, speedValue);
  ledcWrite(ENB, speedValue / 2);
  currentMove = "BR";
}

String movementText(String m) {
  if (m == "F") return "Forward";
  if (m == "B") return "Backward";
  if (m == "L") return "Left";
  if (m == "R") return "Right";
  if (m == "FL") return "Forward Left";
  if (m == "FR") return "Forward Right";
  if (m == "BL") return "Backward Left";
  if (m == "BR") return "Backward Right";
  return "Stopped";
}

void handleCommand(String cmd) {
  if (cmd == "F") forward();
  else if (cmd == "B") backward();
  else if (cmd == "L") left();
  else if (cmd == "R") right();
  else if (cmd == "FL") forwardLeft();
  else if (cmd == "FR") forwardRight();
  else if (cmd == "BL") backwardLeft();
  else if (cmd == "BR") backwardRight();
  else stopCar();
}

String htmlPage() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
  <title>ESP32 Car</title>
  <style>
    *{box-sizing:border-box;-webkit-tap-highlight-color:transparent;font-family:Arial,sans-serif}
    body{
      margin:0;
      min-height:100vh;
      display:flex;
      justify-content:center;
      align-items:center;
      background:linear-gradient(135deg,#0f172a,#1e293b);
      color:#fff;
      padding:16px;
    }
    .card{
      width:100%;
      max-width:430px;
      background:rgba(255,255,255,0.08);
      border:1px solid rgba(255,255,255,0.12);
      border-radius:28px;
      padding:20px;
      box-shadow:0 14px 32px rgba(0,0,0,0.35);
      backdrop-filter:blur(8px);
      text-align:center;
    }
    h1{margin:0;font-size:28px}
    .sub{margin-top:8px;color:#cbd5e1;font-size:14px}
    .joy-wrap{
      margin:22px auto 18px;
      width:280px;
      height:280px;
      position:relative;
      border-radius:50%;
      background:radial-gradient(circle at center, rgba(255,255,255,0.14), rgba(255,255,255,0.05));
      border:2px solid rgba(255,255,255,0.12);
      box-shadow:inset 0 8px 20px rgba(0,0,0,0.2);
      touch-action:none;
      user-select:none;
    }
    .joy-knob{
      width:92px;
      height:92px;
      border-radius:50%;
      position:absolute;
      left:94px;
      top:94px;
      background:linear-gradient(135deg,#38bdf8,#2563eb);
      box-shadow:0 10px 20px rgba(0,0,0,0.35);
      display:flex;
      align-items:center;
      justify-content:center;
      font-size:28px;
      font-weight:bold;
      transition:transform 0.04s linear;
    }
    .section{
      margin-top:18px;
      background:rgba(255,255,255,0.07);
      border-radius:18px;
      padding:16px;
      text-align:left;
    }
    .label{
      font-size:15px;
      margin-bottom:10px;
      font-weight:700;
      color:#e2e8f0;
    }
    .speed-row{
      display:flex;
      align-items:center;
      gap:12px;
    }
    input[type=range]{width:100%}
    .speed-value{
      min-width:44px;
      text-align:right;
      font-weight:700;
    }
    .row{
      display:flex;
      gap:12px;
      margin-top:16px;
    }
    .hold-btn{
      flex:1;
      padding:16px;
      font-size:20px;
      border:none;
      border-radius:16px;
      color:white;
      font-weight:bold;
    }
    .fwd{background:linear-gradient(135deg,#22c55e,#16a34a)}
    .bwd{background:linear-gradient(135deg,#f97316,#ea580c)}
    .status{
      margin-top:16px;
      background:rgba(255,255,255,0.08);
      border-radius:16px;
      padding:14px;
      font-weight:700;
      color:#f8fafc;
    }
    .hint{
      margin-top:10px;
      color:#94a3b8;
      font-size:12px;
    }
  </style>
</head>
<body>
  <div class="card">
    <h1>ESP32 Car</h1>
    <div class="sub">Hold to move • Release to stop</div>

    <div class="joy-wrap" id="joystick">
      <div class="joy-knob" id="knob">●</div>
    </div>

    <div class="row">
      <button class="hold-btn fwd"
        ontouchstart="holdCmd('F')" ontouchend="holdStop()"
        onmousedown="holdCmd('F')" onmouseup="holdStop()" onmouseleave="holdStop()">
        Forward
      </button>
      <button class="hold-btn bwd"
        ontouchstart="holdCmd('B')" ontouchend="holdStop()"
        onmousedown="holdCmd('B')" onmouseup="holdStop()" onmouseleave="holdStop()">
        Backward
      </button>
    </div>

    <div class="section">
      <div class="label">Speed Control</div>
      <div class="speed-row">
        <input type="range" min="120" max="255" value=")rawliteral" + String(speedValue) + R"rawliteral(" id="speedSlider">
        <div class="speed-value" id="speedText">)rawliteral" + String(speedValue) + R"rawliteral(</div>
      </div>
    </div>

    <div class="status" id="status">Status: )rawliteral" + movementText(currentMove) + R"rawliteral(</div>
    <div class="hint">Wi-Fi: ESP32_CAR | IP: 192.168.4.1</div>
  </div>

<script>
const joystick = document.getElementById('joystick');
const knob = document.getElementById('knob');
const statusEl = document.getElementById('status');
const slider = document.getElementById('speedSlider');
const speedText = document.getElementById('speedText');

let active = false;
let lastCmd = "S";
const radius = 94;

function setStatus(cmd){
  let txt = "Stopped";
  if(cmd==="F") txt="Forward";
  else if(cmd==="B") txt="Backward";
  else if(cmd==="L") txt="Left";
  else if(cmd==="R") txt="Right";
  else if(cmd==="FL") txt="Forward Left";
  else if(cmd==="FR") txt="Forward Right";
  else if(cmd==="BL") txt="Backward Left";
  else if(cmd==="BR") txt="Backward Right";
  statusEl.innerText = "Status: " + txt;
}

function sendCmd(cmd){
  if(cmd === lastCmd) return;
  lastCmd = cmd;
  fetch('/cmd?d=' + cmd).catch(()=>{});
  setStatus(cmd);
}

function holdCmd(cmd){
  sendCmd(cmd);
}

function holdStop(){
  sendCmd("S");
}

function resetKnob(){
  knob.style.transform = `translate(0px, 0px)`;
}

function updateJoystick(clientX, clientY){
  const rect = joystick.getBoundingClientRect();
  const cx = rect.left + rect.width/2;
  const cy = rect.top + rect.height/2;

  let dx = clientX - cx;
  let dy = clientY - cy;

  const dist = Math.sqrt(dx*dx + dy*dy);
  if(dist > radius){
    dx = dx / dist * radius;
    dy = dy / dist * radius;
  }

  knob.style.transform = `translate(${dx}px, ${dy}px)`;

  const dead = 22;
  let cmd = "S";

  if (Math.abs(dx) < dead && Math.abs(dy) < dead) cmd = "S";
  else if (dy < -dead && Math.abs(dx) < dead) cmd = "F";
  else if (dy > dead && Math.abs(dx) < dead) cmd = "B";
  else if (dx < -dead && Math.abs(dy) < dead) cmd = "L";
  else if (dx > dead && Math.abs(dy) < dead) cmd = "R";
  else if (dy < -dead && dx < -dead) cmd = "FL";
  else if (dy < -dead && dx > dead) cmd = "FR";
  else if (dy > dead && dx < -dead) cmd = "BL";
  else if (dy > dead && dx > dead) cmd = "BR";

  sendCmd(cmd);
}

function stopJoystick(){
  active = false;
  resetKnob();
  sendCmd("S");
}

joystick.addEventListener('touchstart', (e)=>{
  active = true;
  const t = e.touches[0];
  updateJoystick(t.clientX, t.clientY);
}, {passive:false});

joystick.addEventListener('touchmove', (e)=>{
  if(!active) return;
  e.preventDefault();
  const t = e.touches[0];
  updateJoystick(t.clientX, t.clientY);
}, {passive:false});

joystick.addEventListener('touchend', ()=>{
  stopJoystick();
});

joystick.addEventListener('mousedown', (e)=>{
  active = true;
  updateJoystick(e.clientX, e.clientY);
});

window.addEventListener('mousemove', (e)=>{
  if(!active) return;
  updateJoystick(e.clientX, e.clientY);
});

window.addEventListener('mouseup', ()=>{
  if(active) stopJoystick();
});

slider.addEventListener('input', ()=>{
  const val = slider.value;
  speedText.innerText = val;
  fetch('/speed?value=' + val).catch(()=>{});
});
</script>
</body>
</html>
)rawliteral";

  return page;
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  ledcAttach(ENA, pwmFreq, pwmResolution);
  ledcAttach(ENB, pwmFreq, pwmResolution);

  setSpeed(speedValue);
  stopCar();

  WiFi.softAP(ssid, password);
  server.begin();

  Serial.println("WiFi AP Started");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  String request = client.readStringUntil('\r');
  client.clear();

  if (request.indexOf("GET /cmd?d=") >= 0) {
    int s = request.indexOf("d=") + 2;
    int e = request.indexOf(" ", s);
    String cmd = request.substring(s, e);
    handleCommand(cmd);

    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/plain");
    client.println("Connection: close");
    client.println();
    client.println("OK");
  }
  else if (request.indexOf("GET /speed?value=") >= 0) {
    int s = request.indexOf("value=") + 6;
    int e = request.indexOf(" ", s);
    String val = request.substring(s, e);
    setSpeed(val.toInt());

    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/plain");
    client.println("Connection: close");
    client.println();
    client.println(speedValue);
  }
  else {
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html");
    client.println("Connection: close");
    client.println();
    client.println(htmlPage());
  }

  delay(1);
  client.stop();
}
