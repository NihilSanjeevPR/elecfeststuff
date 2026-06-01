#include <MPU6050.h>
#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>

MPU6050 mpu(0x68);
int16_t ax,ay,az,gx,gy,gz;

const char* ssid = "priyarams";
const char* password = "hilthin11";
WebServer server(80);
void handleRoot() {
  String html = "<html><body>";
  html += "<h1>MPU6050 Data</h1>";
  html += "<p>Accel X: " + String(ax) + "</p>";
  html += "<p>Accel Y: " + String(ay) + "</p>";
  html += "<p>Accel Z: " + String(az) + "</p>";
  html += "<p>Gyro X: " + String(gx) + "</p>";
  html += "<p>Gyro Y: " + String(gy) + "</p>";
  html += "<p>Gyro Z: " + String(gz) + "</p>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}
void setup() {
  // put your setup code here, to run once:
  server.on("/", handleRoot);
  Serial.begin(115200);
  WiFi.begin(ssid,password);
  while(WiFi.status() != WL_CONNECTED){
    delay(1000);
    Serial.print(".");
  }
  Serial.println("Connected");
  Serial.println(WiFi.localIP());
  Wire.begin(21,22);
  Serial.println("Initialising MPU6050");
  mpu.initialize();
  mpu.setXAccelOffset(0);
  mpu.setYAccelOffset(0); 
  mpu.setZAccelOffset(0); 
  mpu.setXGyroOffset(0); 
  mpu.setYGyroOffset(0);  
  mpu.setZGyroOffset(0);
  server.begin();
}

void loop() {
  server.handleClient();
  mpu.getMotion6(&ax,&ay,&az,&gx,&gy,&gz);
  Serial.println("Accelerometer values:");
  Serial.print(ax); Serial.print("\t");
  Serial.print(ay); Serial.print("\t");
  Serial.println(az);
  Serial.println("Gyroscope values:");
  Serial.print(gx); Serial.print("\t");
  Serial.print(gy); Serial.print("\t");
  Serial.println(gz);
  delay(1000);
}
