#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP8266WiFi.h>
#include <ThingSpeak.h>
// #include <WiFiClient.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const char *ssid = "V2036";
const char *pass = "saffron12348";

unsigned long  CH_ID = 2057323;
const char* WRITE_KEY = "083ODZARVJ4VSUM8";
WiFiClient client;
int sensorVal = 0;
void welcome()
{
  display.setCursor(0, 0);
  display.setTextSize(2);
  display.println("Smart");
  display.println("Moisture");
  display.println("Detector");
  display.display();
  display.startscrollright(0x00, 0x07);
  delay(2000);
  display.stopscroll();
  delay(1000);
  display.startscrollleft(0x00, 0x07);
  delay(2000);
  display.stopscroll();
  delay(1000);
  display.startscrolldiagright(0x00, 0x07);
  delay(2000);
  display.startscrolldiagleft(0x00, 0x07);
  delay(2000);
  display.stopscroll();
  display.clearDisplay();
}
void made_with_love()
{

  // Calculate the width and height of the text
  int16_t x, y;
  uint16_t w1, h1, w2, h2, w3, h3;

  display.getTextBounds("Made with", 0, 0, &x, &y, &w1, &h1);
  display.getTextBounds("\x03", 0, 0, &x, &y, &w2, &h2);
  display.getTextBounds("by VPS", 0, 0, &x, &y, &w3, &h3);

  uint16_t totalHeight = h1 + h2 + h3 + 2 * 2; // 2 pixels padding between each line
  uint16_t startY = (SCREEN_HEIGHT - totalHeight) / 2;

  // Center the first line
  uint16_t startX1 = (SCREEN_WIDTH - (w1 + w2)) / 2;
  display.setCursor(startX1, startY);
  display.print("Made with ");

  // Center the second line
  uint16_t startX2 = (SCREEN_WIDTH - w2) / 2;
  display.setCursor(startX2, startY + h1 + 2);
  display.println("\x03");

  // Center the third line
  uint16_t startX3 = (SCREEN_WIDTH - w3) / 2;
  display.setCursor(startX3, startY + h1 + h2 + 2 * 2);
  display.println("by VPS");

  display.display();
  delay(200);
  display.clearDisplay();
}

void displayLoading()
{
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.clearDisplay();
  display.drawCircle(64, 32, 14, WHITE);
  display.setCursor(30, 55);
  display.println("Connecting...");
  display.display();

  // Wait for WiFi connection
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    display.fillCircle(64, 32, 7, WHITE);
    display.display();
    delay(300);
    // display.clearDisplay();
    delay(300);
    display.drawCircle(64, 32, 7, WHITE);
    display.display();
    delay(2000);
  }

  // WiFi connected, clear the display
  display.clearDisplay();
  display.display();
}

void displaySensorValues(int value)
{
  display.clearDisplay();
  display.setCursor(40, 0);
  display.println("Sensor Value");
  display.setCursor(0, 10);
  display.print("Moisture: ");
  // display.display();
  display.print(value);
  display.print("%");
  display.display();
}

void setup()
{
  Serial.begin(9600);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  welcome();
  display.setTextSize(2);
  made_with_love();

  WiFi.begin(ssid, pass);
  ThingSpeak.begin(client);
  displayLoading();
}

void loop()
{
  sensorVal = analogRead(A0);
  int moisturePercentage = map(sensorVal, 1023, 0, 0, 100);
  Serial.println(moisturePercentage);
  displaySensorValues(moisturePercentage);
  ThingSpeak.setField(1, moisturePercentage);

  int code = ThingSpeak.writeFields(CH_ID, WRITE_KEY);
  if (code == 200)
  {
    Serial.println("Channel update successful.");
  }
  else
  {
    Serial.println("Problem updating channel. HTTP error code " + String(code));
  }
}
