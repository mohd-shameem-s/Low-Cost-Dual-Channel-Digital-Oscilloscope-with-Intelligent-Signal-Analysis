#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const char* ssid = "SCOPE";
const char* password = "1234567890";

WebServer server(80);

// -------- LCD --------
LiquidCrystal_I2C lcd(0x27, 16, 2);

// -------- PINS --------
#define CH1 34
#define CH2 35
#define BTN 4

#define BUFFER 300

int ch1[BUFFER];
int ch2[BUFFER];
int indexPos = 0;

int sampleDelay = 40;

// -------- METRICS --------
float freq1=0, freq2=0;
float rms1=0, rms2=0;
float peak1=0, peak2=0;

// -------- BUTTON --------
int displayMode = 0;

// -------- TIMERS --------
unsigned long lastCalc = 0;
unsigned long lastLCD = 0;

// -------- NOISE FILTER --------
int readStable(int pin){
  long sum = 0;
  for(int i=0;i<8;i++){
    sum += analogRead(pin);
    delayMicroseconds(20);
  }
  return sum / 8;
}

// -------- CALCULATIONS --------
float calcFreq(int *data){
  int crossings=0;
  for(int i=1;i<BUFFER;i++){
    if(data[i-1] < 2000 && data[i] >= 2000) crossings++;
  }
  float t=(BUFFER * sampleDelay)/1000000.0;
  return crossings / t;
}

void calcMetrics(int *data,float &r,float &p){
  float sum=0; p=0;
  for(int i=0;i<BUFFER;i++){
    float v=(data[i]/4095.0)*3.3;
    sum += v*v;
    if(v>p) p=v;
  }
  r=sqrt(sum/BUFFER);
}

// -------- BUTTON (FINAL FIX) --------
void handleButton(){

  static bool lastReading = HIGH;
  static bool stableState = HIGH;
  static unsigned long lastDebounceTime = 0;

  bool reading = digitalRead(BTN);

  if (reading != lastReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > 50) {

    if (reading != stableState) {
      stableState = reading;

      if (stableState == LOW) {
        displayMode++;
        if(displayMode > 2) displayMode = 0;

        Serial.println("BTN OK");
      }
    }
  }

  lastReading = reading;
}

// -------- LCD --------
void updateLCD(){

  lcd.clear();

  if(displayMode==0){
    lcd.setCursor(0,0);
    lcd.print("CH1 F:");
    lcd.print(freq1,0);

    lcd.setCursor(0,1);
    lcd.print("R:");
    lcd.print(rms1,1);
    lcd.print(" P:");
    lcd.print(peak1,1);
  }
  else if(displayMode==1){
    lcd.setCursor(0,0);
    lcd.print("CH2 F:");
    lcd.print(freq2,0);

    lcd.setCursor(0,1);
    lcd.print("R:");
    lcd.print(rms2,1);
    lcd.print(" P:");
    lcd.print(peak2,1);
  }
  else{
    lcd.setCursor(0,0);
    lcd.print("F1:");
    lcd.print(freq1,0);
    lcd.print(" F2:");
    lcd.print(freq2,0);

    lcd.setCursor(0,1);
    lcd.print("R1:");
    lcd.print(rms1,1);
    lcd.print(" R2:");
    lcd.print(rms2,1);
  }
}

// -------- YOUR UI (UNCHANGED) --------
String webpage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<title>Dual Channel Oscilloscope</title>

<style>
body {
    background:#0b1a2a;
    color:#0ff;
    text-align:center;
    font-family:Arial;
}

canvas {
    border:2px solid #0ff;
    background:#001;
}

button {
    margin:6px;
    padding:10px 18px;
    background:#022;
    color:#0ff;
    border:1px solid #0ff;
    border-radius:8px;
    cursor:pointer;
    transition:0.3s;
}

button:hover {
    background:#033;
    box-shadow:0 0 10px #0ff;
}

.activeBtn {
    background:#0ff !important;
    color:#000 !important;
}
</style>

</head>

<body>

<h2> Dual Channel Oscilloscope </h2>

<canvas id="scope" width="1000" height="400"></canvas><br>

<button onclick="setMode(0)">CH1</button>
<button onclick="setMode(1)">CH2</button>
<button onclick="setMode(2)">DUAL</button>

<br>

<button onclick="startScope()">▶ Play</button>
<button onclick="stopScope()">⏸ Pause</button>
<button onclick="savePNG()">💾 Save</button>

<p>Frequency CH1: <span id="freq">0</span> Hz</p>
<p>RMS CH1: <span id="rms">0</span> V | Peak: <span id="peak">0</span> V</p>

<script>
const canvas = document.getElementById("scope");
const ctx = canvas.getContext("2d");

let mode = 2;
let intervalId = null;

function setMode(m){ mode = m; }

function drawGrid(){
    const padding = 30;
    const width = 1000;
    const height = 400;

    ctx.strokeStyle="#022";

    for(let x=0;x<width;x+=50){
        ctx.beginPath();
        ctx.moveTo(x,padding);
        ctx.lineTo(x,height-padding);
        ctx.stroke();
    }

    for(let y=padding;y<height-padding;y+=50){
        ctx.beginPath();
        ctx.moveTo(0,y);
        ctx.lineTo(width,y);
        ctx.stroke();
    }

    ctx.strokeStyle="#0ff";
    ctx.beginPath();
    ctx.moveTo(0,height/2);
    ctx.lineTo(width,height/2);
    ctx.stroke();
}

function drawWave(data,color){
    const padding = 30;
    const usableHeight = 340;

    ctx.strokeStyle=color;
    ctx.shadowBlur = 8;
    ctx.shadowColor = color;

    ctx.beginPath();

    for(let i=0;i<data.length;i++){
        let x = i*(1000/data.length);
        let scaled = (data[i]/4095)*usableHeight;
        let y = padding + (usableHeight - scaled);

        if(i==0) ctx.moveTo(x,y);
        else ctx.lineTo(x,y);
    }

    ctx.stroke();
    ctx.shadowBlur = 0;
}

function calcMetrics(data){
    let sum=0, peak=0;
    for(let v of data){
        let volt=(v/4095)*3.3;
        sum += volt*volt;
        if(volt>peak) peak=volt;
    }
    document.getElementById("rms").innerText=Math.sqrt(sum/data.length).toFixed(2);
    document.getElementById("peak").innerText=peak.toFixed(2);
}

async function update(){
    let d=await (await fetch('/data')).json();
    ctx.clearRect(0,0,1000,400);
    drawGrid();

    if(mode==0){ drawWave(d.ch1,"cyan"); calcMetrics(d.ch1); }
    else if(mode==1){ drawWave(d.ch2,"yellow"); calcMetrics(d.ch2); }
    else{ drawWave(d.ch1,"cyan"); drawWave(d.ch2,"yellow"); calcMetrics(d.ch1); }

    document.getElementById("freq").innerText=d.freq;
}

function startScope(){ if(!intervalId) intervalId=setInterval(update,60); }
function stopScope(){ clearInterval(intervalId); intervalId=null; }

function savePNG(){
    let link=document.createElement('a');
    link.download='oscilloscope.png';
    link.href=canvas.toDataURL();
    link.click();
}

startScope();
</script>

</body>
</html>
)rawliteral";

// -------- ROUTES --------
void handleRoot(){ server.send(200,"text/html",webpage); }

void handleData(){

  String json="{\"ch1\":[";

  for(int i=0;i<BUFFER;i++){
    int idx=(indexPos+i)%BUFFER;
    json += ch1[idx];
    if(i<BUFFER-1) json+=",";
  }

  json += "],\"ch2\":[";

  for(int i=0;i<BUFFER;i++){
    int idx=(indexPos+i)%BUFFER;
    json += ch2[idx];
    if(i<BUFFER-1) json+=",";
  }

  json += "],\"freq\":"+String(freq1,1)+"}";

  server.send(200,"application/json",json);
}

// -------- SETUP --------
void setup(){
  Serial.begin(115200);

  pinMode(BTN, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();

  analogSetAttenuation(ADC_11db);

  WiFi.begin(ssid,password);
  while(WiFi.status()!=WL_CONNECTED){ delay(500); }

  Serial.println(WiFi.localIP());

  server.on("/",handleRoot);
  server.on("/data",handleData);

  server.begin();
}

// -------- LOOP --------
void loop(){

  ch1[indexPos] = readStable(CH1);
  ch2[indexPos] = readStable(CH2);

  // Serial Plotter
  Serial.print(ch1[indexPos]);
  Serial.print(",");
  Serial.println(ch2[indexPos]);

  indexPos++;
  if(indexPos>=BUFFER) indexPos=0;

  if(millis()-lastCalc>200){
    calcMetrics(ch1,rms1,peak1);
    calcMetrics(ch2,rms2,peak2);
    freq1=calcFreq(ch1);
    freq2=calcFreq(ch2);
    lastCalc=millis();
  }

  if(millis()-lastLCD>300){
    updateLCD();
    lastLCD=millis();
  }

  handleButton();
  server.handleClient();

  delayMicroseconds(sampleDelay);
}