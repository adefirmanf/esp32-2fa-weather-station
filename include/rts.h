#include <WiFi.h>
#include <Arduino.h>

#ifndef WIFI_SSID
#define WIFI_SSID "your_wifi_ssid"
#endif

#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD "your_wifi_password"
#endif

#ifndef NTP_SERVER
#define NTP_SERVER "id.pool.ntp.org"
#endif

#ifndef NTP_TIMEZONE
#define NTP_TIMEZONE "WIB-7"
#endif

const char *ssid = WIFI_SSID;
const char *password = WIFI_PASSWORD;

void connectToWiFi()
{
 Serial.print("Connecting to WiFi: ");
 Serial.println(ssid);

 WiFi.begin(ssid, password);

 // Wait for connection
 int retries = 0;
 while (WiFi.status() != WL_CONNECTED && retries < 20)
 {
		delay(500);
		Serial.print(".");
		retries++;
 }

 if (WiFi.status() == WL_CONNECTED)
 {
		Serial.println("\n✅ WiFi connected!");
		Serial.print("IP Address: ");
		Serial.println(WiFi.localIP());
 }
 else
 {
		Serial.println("\n❌ Failed to connect to WiFi");
 }
}