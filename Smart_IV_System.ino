#include <WiFi.h>
#include <WebServer.h>

// Smart IV Monitoring System - ESP32
// Assumption: HX711 load cell measures IV bottle weight.
// Configure these values after calibrating your own load cell.

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

const int HX711_DOUT = 34;
const int HX711_SCK  = 32;
const int ALERT_PIN  = 25;
const int LED_PIN    = 2;

WebServer server(80);

// Replace with the calibration value obtained from your hardware.
float calibrationFactor = 1.0;
float currentWeight = 0.0;
float lowThreshold = 100.0;   // grams

// Minimal HX711 bit-bang read function.
long readHX711Raw() {
  while (digitalRead(HX711_DOUT) == HIGH) {
    delay(1);
  }

  unsigned long value = 0;
  for (int i = 0; i < 24; i++) {
    digitalWrite(HX711_SCK, HIGH);
    delayMicroseconds(1);
    value = (value << 1) | digitalRead(HX711_DOUT);
    digitalWrite(HX711_SCK, LOW);
    delayMicroseconds(1);
  }

  digitalWrite(HX711_SCK, HIGH);
  delayMicroseconds(1);
  value ^= 0x800000;
  digitalWrite(HX711_SCK, LOW);

  return (long)value;
}

float getWeight() {
  const int samples = 10;
  long total = 0;

  for (int i = 0; i < samples; i++) {
    total += readHX711Raw();
  }

  float average = total / (float)samples;
  return average / calibrationFactor;
}

String getStatus() {
  if (currentWeight <= 0) return "Check Sensor";
  if (currentWeight <= lowThreshold) return "LOW IV LEVEL";
  return "IV LEVEL NORMAL";
}

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Smart IV Monitoring System</title>
<style>
body { font-family: Arial; text-align: center; margin: 30px; background: #f4f4f4; }
.card { max-width: 500px; margin: auto; padding: 25px; background: white; border-radius: 12px; }
.value { font-size: 42px; margin: 20px; }
.status { font-size: 22px; font-weight: bold; }
</style>
</head>
<body>
<div class="card">
<h1>Smart IV Monitoring System</h1>
<div class="value" id="weight">Loading...</div>
<div class="status" id="status"></div>
<p>Automatic refresh every 3 seconds</p>
</div>
<script>
async function updateData() {
  const response = await fetch('/data');
  const data = await response.json();
  document.getElementById('weight').innerText = data.weight + ' g';
  document.getElementById('status').innerText = data.status;
}
updateData();
setInterval(updateData, 3000);
</script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

void handleData() {
  String json = "{\"weight\":" + String(currentWeight, 1) +
                ",\"status\":\"" + getStatus() + "\"}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  pinMode(HX711_DOUT, INPUT);
  pinMode(HX711_SCK, OUTPUT);
  pinMode(ALERT_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(HX711_SCK, LOW);
  digitalWrite(ALERT_PIN, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi connected");
  Serial.print("Open this IP in a browser: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();

  currentWeight = getWeight();

  if (currentWeight > 0 && currentWeight <= lowThreshold) {
    digitalWrite(ALERT_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(ALERT_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }

  delay(500);
}
