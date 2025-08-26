ARDUINO CODE FOR RADIO 
#include <Wire.h> 
#include <SPI.h> 
#include <SD.h> 
#include <Adafruit_SSD1306.h> 
// ==== Pin Definitions ==== 
#define SDA_PIN 21 
#define SCL_PIN 22 
#define SD_CS    5 
#define SD_MOSI 23 
#define SD_MISO 19 
#define SD_SCK  18 
#define BT_TX 17 
#define BT_RX 16 
#define BTN1 32 
#define BTN2 33 
#define ENC_A 34 
#define ENC_B 35 
// ==== OLED ==== 
#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1); 
// ==== Bluetooth UART ==== 
HardwareSerial BTserial(1);  // UART1 
void setup() { 
Serial.begin(115200); 
// I2C init 
Wire.begin(SDA_PIN, SCL_PIN); 
// OLED init 
if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
Serial.println("OLED not found"); 
while (1); 
} 
display.clearDisplay(); 
display.setTextSize(1); 
display.setTextColor(SSD1306_WHITE); 
display.setCursor(0,0); 
display.println("Smart Radio Booting..."); 
display.display(); 
// SD Card init 
if (!SD.begin(SD_CS)) { 
Serial.println("SD init failed!"); 
} else { 
Serial.println("SD init OK"); 
} 
// Buttons / Encoder 
pinMode(BTN1, INPUT_PULLUP); 
pinMode(BTN2, INPUT_PULLUP); 
pinMode(ENC_A, INPUT); 
pinMode(ENC_B, INPUT); 
// UART for Bluetooth module 
BTserial.begin(9600, SERIAL_8N1, BT_RX, BT_TX); 
display.println("Init done"); 
display.display(); 
} 
void loop() { 
// Example: read buttons 
if (digitalRead(BTN1) == LOW) { 
Serial.println("Button 1 pressed"); 
display.clearDisplay(); 
display.setCursor(0,0); 
display.println("BTN1 pressed"); 
display.display(); 
} 
if (digitalRead(BTN2) == LOW) { 
Serial.println("Button 2 pressed"); 
display.clearDisplay(); 
display.setCursor(0,0); 
display.println("BTN2 pressed"); 
display.display(); 
} 
// Example: check SD 
File root = SD.open("/"); 
if (root) { 
File entry = root.openNextFile(); 
if (entry) { 
Serial.print("File: "); 
Serial.println(entry.name()); 
entry.close(); 
} 
root.close(); 
} 
// Example: UART to BT module 
if (BTserial.available()) { 
String msg = BTserial.readStringUntil('\n'); 
Serial.println("BT says: " + msg); 
} 
delay(500); 
} 