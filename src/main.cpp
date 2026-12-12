// GxEPD2_HelloWorld.ino by Jean-Marc Zingg
//
// Display Library example for SPI e-paper panels from Dalian Good Display and boards from Waveshare.
// Requires HW SPI and Adafruit_GFX. Caution: the e-paper panels require 3.3V supply AND data lines!
//
// Display Library based on Demo Example from Good Display: https://www.good-display.com/companyfile/32/
//
// Author: Jean-Marc Zingg
//
// Version: see library.properties
//
// Library: https://github.com/ZinggJM/GxEPD2

// Supporting Arduino Forum Topics (closed, read only):
// Good Display ePaper for Arduino: https://forum.arduino.cc/t/good-display-epaper-for-arduino/419657
// Waveshare e-paper displays with SPI: https://forum.arduino.cc/t/waveshare-e-paper-displays-with-spi/467865
//
// Add new topics in https://forum.arduino.cc/c/using-arduino/displays/23 for new questions and issues

// see GxEPD2_wiring_examples.h for wiring suggestions and examples
// if you use a different wiring, you need to adapt the constructor parameters!

#include <ESP8266WiFi.h> // Include the Wi-Fi library
#include <ESP8266HTTPClient.h>
#include <secrets.h>
#include <ArduinoJson.h>
#include <stdlib.h> /* atoi */

#include <GxEPD2_BW.h>
#include <GxEPD2_3C.h>
#include <GxEPD2_4C.h>
#include <GxEPD2_7C.h>
#include <Fonts/FreeMonoBold9pt7b.h>

// select the display class and display driver class in the following file (new style):
#include "GxEPD2_display_selection_new_style.h"

#define NUMBER_OF_DISPLAY_ITEMS 5

// alternately you can copy the constructor from GxEPD2_display_selection.h or GxEPD2_display_selection_added.h to here
// e.g. for Wemos D1 mini:
// GxEPD2_BW<GxEPD2_154_D67, GxEPD2_154_D67::HEIGHT> display(GxEPD2_154_D67(/*CS=D8*/ SS, /*DC=D3*/ 0, /*RST=D4*/ 2, /*BUSY=D2*/ 4)); // GDEH0154D67

// for handling alternative SPI pins (ESP32, RP2040) see example GxEPD2_Example.ino

void displayData(String output[NUMBER_OF_DISPLAY_ITEMS]);
void displayDataSingle(String weatherResponse, uint16_t x = -1, uint16_t y = -1);
String readWeather(const char *serverName);
String fetchQuote();
void cleanWeather(String output[]);
String convert24TimeTo12(String inputTime);
String split(String inputString, String delimiter, int whatFreakingNumberIWantBecauseICantReturnAnArray);

// TODO MAKE SECRET
const char *ssid = SECRET_WIFI_SSID;         // The SSID (name) of the Wi-Fi network you want to connect to
const char *password = SECRET_WIFI_PASSWORD; // The password of the Wi-Fi network

// TODO MAKE SECRET
// Am lazy, so just hid whole URL instead of just the location, but use api.open-meteo
char const *forecastServer = SECRET_WEATHER_API;

void setup()
{
  pinMode(2, OUTPUT);
  digitalWrite(2, HIGH);
  // display.init(115200); // default 10ms reset pulse, e.g. for bare panels with DESPI-C02
  display.init(115200, true, 2, false); // USE THIS for Waveshare boards with "clever" reset circuit, 2ms reset pulse

  displayDataSingle("Loading new data..."); // need to figure out how to get this working

  String output[10] = {}; // for some reason, making this NUMBER_OF_DISPLAY_ITEMS long instead of 10 traps it in a loop...

  delay(5000);

  WiFi.begin(ssid, password); // Connect to the network

  while (WiFi.status() != WL_CONNECTED)
  { // Wait for the Wi-Fi to connect
    delay(1000);
  }

  cleanWeather(output); // should be saving all the data we need to print

  // then print everything in output here

  displayData(output);

  display.hibernate();
}

String readWeather(const char *serverName)
{
  WiFiClient client;
  HTTPClient http;

  http.begin(client, serverName);

  // Send HTTP POST request
  int httpResponseCode = http.GET();

  String payload = "{}";

  if (httpResponseCode > 0)
  {
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    payload = http.getString();
  }
  else
  {
    Serial.print("Error code: ");
    Serial.println(httpResponseCode);
  }
  // Free resources
  http.end();

  return payload;
}

void cleanWeather(String output[])
{
  String weatherResponse = readWeather(forecastServer);

  JsonDocument doc;
  deserializeJson(doc, weatherResponse);

  String sunrise = String("Sunrise: ") + convert24TimeTo12(doc["daily"]["sunrise"]);
  String sunset = String("Sunset: ") + convert24TimeTo12(doc["daily"]["sunset"]);
  String tempMax = String("High: ") + String(doc["daily"]["temperature_2m_max"][0]) + String("F");
  String tempLow = String("Low: ") + String(doc["daily"]["temperature_2m_min"][0]) + String("F");
  String rain = String("Chance of rain: ") + String(doc["daily"]["precipitation_probability_max"][0]) + String("%");
  String quote = fetchQuote();

  output[0] = sunrise;
  output[1] = sunset;
  output[2] = tempMax;
  output[3] = tempLow;
  output[4] = rain;
  output[5] = quote;
};

String convert24TimeTo12(String inputTime) // example of desired conversion: "2026-12-05T06:59" => 6:59AM
{
  String rawTime = split(inputTime, "T", 1);
  String output = "";

  int hour = atoi(split(rawTime, ":", 0).c_str());
  int minute = atoi(split(rawTime, ":", 1).c_str());
  String niceMinute = ""; // will have a second zero added if needed

  if (minute < 10)
  { // add a second zero to minutes if needed
    niceMinute = String("0") + String(minute);
  }

  if (hour > 12)
  {
    hour = hour - 12;
    output = String(hour) + String(":") + niceMinute + String("PM");
  }
  else
  {
    output = String(hour) + String(":") + niceMinute + String("AM");
  }

  return output;
};

String split(String inputString, String delimiter, int whatFreakingNumberIWantBecauseICantReturnAnArray)
{ // only will split up to 20 times. Can probably fix, but too much work. Also should really return everything, but still too much work
  String strs[20];
  int StringCount = 0;

  while (inputString.length() > 0)
  {
    int index = inputString.indexOf(delimiter);
    if (index == -1) // No space found
    {
      strs[StringCount++] = inputString;
      break;
    }
    else
    {
      strs[StringCount++] = inputString.substring(0, index);
      inputString = inputString.substring(index + 1);
    }
  }

  return strs[whatFreakingNumberIWantBecauseICantReturnAnArray];
};

// displays everything in the array
void displayData(String output[NUMBER_OF_DISPLAY_ITEMS])
{
  display.setRotation(3);
  display.setFont(&FreeMonoBold9pt7b);
  display.setTextColor(GxEPD_BLACK);
  int16_t tbx, tby;
  uint16_t tbw, tbh;
  display.setFullWindow();
  display.firstPage();
  do
  {
    for (int i = 0; i <= NUMBER_OF_DISPLAY_ITEMS; i++) // for each thing in list
    {
      display.getTextBounds(output[i], 0, 0, &tbx, &tby, &tbw, &tbh);
      // center the bounding box by transposition of the origin:
      int x = ((display.width() - tbw) / 2) - tbx;
      int y = (i + 1) * (display.height() / (NUMBER_OF_DISPLAY_ITEMS + 2));

      // display.fillScreen(GxEPD_WHITE);
      display.setCursor(x, y);
      display.print(output[i]);
    }
  } while (display.nextPage());
};

void displayDataSingle(String weatherResponse, uint16_t x, uint16_t y)
{
  display.setRotation(3);
  display.setFont(&FreeMonoBold9pt7b);
  display.setTextColor(GxEPD_BLACK);
  int16_t tbx, tby;
  uint16_t tbw, tbh;
  display.getTextBounds(weatherResponse, 0, 0, &tbx, &tby, &tbw, &tbh);
  // center the bounding box by transposition of the origin:
  if (x == uint16_t(-1))
  {
    x = ((display.width() - tbw) / 2) - tbx;
  }
  if (y == uint16_t(-1))
  {
    y = ((display.height() - tbh) / 2) - tby;
  }

  display.setFullWindow();
  display.firstPage();
  do
  {
    display.fillScreen(GxEPD_WHITE);
    display.setCursor(x, y);
    display.print(weatherResponse);
  } while (display.nextPage());
};

String fetchQuote()
{
  WiFiClient client;
  HTTPClient http;

  http.begin(client, "http://zenquotes.io/api/today");

  // Send HTTP POST request
  int httpResponseCode = http.GET();

  String payload = "{}";

  if (httpResponseCode > 0)
  {
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    payload = http.getString();
  }
  else
  {
    Serial.print("Error code: ");
    Serial.println(httpResponseCode);
  }
  // Free resources
  http.end();

  JsonDocument doc;
  deserializeJson(doc, payload);

  return String("\"") + String(doc["q"]) + String("\" —") + String(doc["a"]);
}

void loop() {

};