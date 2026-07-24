#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

#define DHTPIN 4
#define DHTTYPE DHT11
#define MQ6_PIN 35
#define FLAME_PIN 27
#define IR_PIN 26
#define BUZZER_PIN 25
#define SDA_PIN 21
#define SCL_PIN 22

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);
WebServer server(80);

const char* ssid = "project7896";
const char* password = "12345678";

IPAddress local_IP(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

float temperature = 0;
float humidity = 0;
int gasValue = 0;
int flameStatus = HIGH;
int obstacleStatus = HIGH;
bool danger = false;

void readSensors();
void updateLCD();
void controlBuzzer();
void handleRoot();
void handleData();

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(MQ6_PIN, INPUT);
  pinMode(FLAME_PIN, INPUT);
  pinMode(IR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();
  Wire.begin(SDA_PIN, SCL_PIN);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Helmet");
  lcd.setCursor(0, 1);
  lcd.print("Monitoring...");
  delay(3000);
  lcd.clear();

  WiFi.softAPConfig(local_IP, gateway, subnet);
  WiFi.softAP(ssid, password);

  Serial.println("=================================");
  Serial.println("SMART HELMET MONITORING");
  Serial.print("Dashboard: http://");
  Serial.println(WiFi.softAPIP());
  Serial.println("=================================");

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();
  readSensors();
  controlBuzzer();
  updateLCD();

  Serial.println("------ LIVE VALUES ------");
  Serial.print("Temp: "); Serial.print(temperature); Serial.println(" C");
  Serial.print("Humidity: "); Serial.print(humidity); Serial.println(" %");
  Serial.print("Gas: "); Serial.println(gasValue);
  Serial.print("Flame: "); Serial.println(flameStatus == LOW ? "Detected" : "Safe");
  Serial.print("Helmet: "); Serial.println(obstacleStatus == LOW ? "Detected" : "Safe");
  Serial.print("Status: "); Serial.println(danger ? "DANGER" : "SAFE");
  Serial.println("-------------------------");

  delay(1000);
}

void readSensors() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t)) temperature = t;
  if (!isnan(h)) humidity = h;

  gasValue = analogRead(MQ6_PIN);
  flameStatus = digitalRead(FLAME_PIN);
  obstacleStatus = digitalRead(IR_PIN);

  danger = (temperature > 50 || humidity > 80 || gasValue > 1800 || flameStatus == LOW || obstacleStatus == LOW);
}

void controlBuzzer() {
  digitalWrite(BUZZER_PIN, danger ? HIGH : LOW);
}

void updateLCD() {
  static unsigned long lastLCD = 0;
  if (millis() - lastLCD < 1000) return;
  lastLCD = millis();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.print(" H:");
  lcd.print(humidity, 0);

  lcd.setCursor(0, 1);
  if (danger) {
    lcd.print("ALERT!");
  } else {
    lcd.print("SAFE");
  }
}

void handleData() {
  readSensors();

  String json = "{";
  json += "\"temperature\":" + String(temperature, 1) + ",";
  json += "\"humidity\":" + String(humidity, 1) + ",";
  json += "\"gas\":" + String(gasValue) + ",";
  json += "\"flame\":\"" + String(flameStatus == LOW ? "Detected" : "Safe") + "\",";
  json += "\"helmet\":\"" + String(obstacleStatus == LOW ? "Detected" : "Safe") + "\",";
  json += "\"danger\":" + String(danger ? "true" : "false");
  json += "}";

  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", json);
}

void handleRoot() {
  String html =
    "<!DOCTYPE html><html><head>"
    "<meta charset='UTF-8'>"
    "<meta name='viewport' content='width=device-width, initial-scale=1'>"
    "<title>Smart Helmet Dashboard</title>"
    "<style>"
    "body{font-family:Arial;background:#0f172a;color:white;text-align:center;margin:0;padding:20px;transition:0.3s;}"
    ".light{background:#f3f4f6;color:black;}"
    ".grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(220px,1fr));gap:16px;max-width:1200px;margin:auto;}"
    ".card{background:#1e293b;padding:20px;border-radius:16px;box-shadow:0 4px 15px rgba(0,0,0,0.3);transition:0.3s;}"
    ".light .card{background:white;color:black;}"
    ".value{font-size:30px;color:#38bdf8;font-weight:bold;}"
    ".status{padding:14px;border-radius:12px;margin:20px auto;max-width:350px;font-size:22px;font-weight:bold;animation:blink 1s infinite;}"
    "button{padding:10px 20px;border:none;border-radius:10px;background:#2563eb;color:white;cursor:pointer;margin:10px;}"
    "@keyframes blink{50%{opacity:0.7;}}"
    "</style></head><body>"

    "<h1>⛑ Smart Helmet Monitoring</h1>"
    "<button onclick='toggleTheme()'>🌗 Toggle Theme</button>"
    "<div id='status' class='status'>Loading...</div>"
    "<div id='updateTime'>Live Monitoring ON</div><br>"

    "<div class='grid'>"
    "<div class='card' id='tempCard'><h3>🌡 Temperature</h3><div class='value' id='temp'>--</div></div>"
    "<div class='card' id='humCard'><h3>💧 Humidity</h3><div class='value' id='hum'>--</div></div>"
    "<div class='card' id='gasCard'><h3>🔥 Gas</h3><div class='value' id='gas'>--</div></div>"
    "<div class='card'><h3>🔥 Flame</h3><div class='value' id='flame'>--</div></div>"
    "<div class='card'><h3>🪖 obstacle</h3><div class='value' id='helmet'>--</div></div>"
    "</div>"

    "<script>"
    "function colorCard(id,val,warn,dang){"
    "let c=document.getElementById(id);"
    "if(val>=dang)c.style.background='#dc2626';"
    "else if(val>=warn)c.style.background='#f59e0b';"
    "else c.style.background='#16a34a';"
    "}"

    "function update(){"
    "fetch('/data')"
    ".then(response=>response.json())"
    ".then(d=>{"

    "document.getElementById('temp').innerHTML=d.temperature+' °C';"
    "document.getElementById('hum').innerHTML=d.humidity+' %';"
    "document.getElementById('gas').innerHTML=d.gas;"
    "document.getElementById('flame').innerHTML=d.flame;"
    "document.getElementById('helmet').innerHTML=d.helmet;"

    "colorCard('tempCard',d.temperature,35,40);"
    "colorCard('humCard',d.humidity,60,80);"
    "colorCard('gasCard',d.gas,1500,2500);"

    "let s=document.getElementById('status');"
    "s.innerHTML=d.danger?'🚨 WORKER UNSAFE':'✅ SAFE STATUS';"
    "s.style.background=d.danger?'#dc2626':'#16a34a';"

    "document.getElementById('updateTime').innerHTML='Updated: '+new Date().toLocaleTimeString();"
    "})"
    ".catch(()=>{"
    "let s=document.getElementById('status');"
    "s.innerHTML='Connection Error';"
    "s.style.background='#f59e0b';"
    "});"
    "}"

    "function toggleTheme(){"
    "document.body.classList.toggle('light');"
    "}"

    "setInterval(update,1000);"
    "update();"
    "</script>"

    "</body></html>";

  server.send(200, "text/html", html);
}