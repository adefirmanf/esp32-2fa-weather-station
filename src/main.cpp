#include <display.h>
#include <rts.h>

// #include <WiFi.h>
#include <ESPmDNS.h>
#include <ArduinoOTA.h>
#include <WebServer.h>
#include <lwip/apps/sntp.h>

#include <Fonts/FreeMonoBold9pt7b.h>
#include <U8g2_for_Adafruit_GFX.h>

#include <totp.h>
U8G2_FOR_ADAFRUIT_GFX u8g2Fonts;

#define BUTTON_PIN 6

#define LED_PIN 8

// Potentiometer Pin
#define CLK_PIN 18
#define DT_PIN 15
#define SW_PIN 13

// Weather data
#include <weather.h>

// Weather update configuration
const unsigned long WEATHER_UPDATE_INTERVAL = 60000; // 1 minute in milliseconds (adjustable)
unsigned long lastWeatherUpdate = 0;
WeatherData currentWeather;
String lastUpdateTime = "Never";

// Menu system variables
int currentMenu = 2; // 1 = 2FA, 2 = Info (start with Info)
unsigned long lastButtonPress = 0;
const unsigned long BUTTON_DEBOUNCE = 200; // 200ms debounce
bool displayNeedsUpdate = false;

// Global variables to track display updates
String lastOTP = "";
String currentOTP = "";

bool displayInitialized = false;
int buttonState = 0;

// Function to read the potentiometer value
int counter = 0;
int currentStateCLK;
int lastStateCLK;
String currentDir = "";

static bool rotaryActive = false;											// State: active/inactive
static unsigned long lastRotaryMillis = 0;		// Last movement time
const unsigned long ROTARY_TIMEOUT = 10000; // 10 seconds
static int rotaryCounter = 0;															// Track rotation accumulation
static const int THRESHOLD = 30;												// Threshold for account change (adjust as needed)

bool needToRefreshDisplay = false;

// Account Counter
int accountCounter = 0;

// Account data (example)
struct Account
{
 String name;
 String seed;
 String currentOTP;
 String previousOTP;
};
// Navigation variables
const int MAX_ACCOUNTS = 4; // Total accounts available

// Default values for accounts (fallback if environment variables not set)
#ifndef ACCOUNT_1_NAME
#endif
#ifndef ACCOUNT_1_SEED
#endif

#ifndef ACCOUNT_2_NAME
#endif
#ifndef ACCOUNT_2_SEED
#endif

#ifndef ACCOUNT_3_NAME
#endif
#ifndef ACCOUNT_3_SEED
#endif

#ifndef ACCOUNT_4_NAME
#endif
#ifndef ACCOUNT_4_SEED
#endif

Account accounts[MAX_ACCOUNTS] = {
				{
								ACCOUNT_1_NAME, // Account name from environment
								ACCOUNT_1_SEED, // Seed from environment
								"Loading...",			// Current OTP
								"Loading...",			// Previous OTP
				},
				{
								ACCOUNT_2_NAME,
								ACCOUNT_2_SEED,
								"Loading...",
								"Loading...",
				},
				{
								ACCOUNT_3_NAME,
								ACCOUNT_3_SEED,
								"Loading...",
								"Loading...",
				},
				{
								ACCOUNT_4_NAME,
								ACCOUNT_4_SEED,
								"Loading...",
								"Loading...",
				}};

int currentAccountIndex = 0;
int lastAccountIndex = -1;

bool isAccountChanged = false;

// \x40 = Cloud
// \x41 = Cloud with Sun
// \x42	= Moon
// \x43 = Rain
// \x44 = Star
// \x45	= Sunny

// Function to get weather icon character based on weather type
// Available icons:
// \x40 = Cloud
// \x41 = Cloud with Sun (Partly Cloudy)
// \x42 = Moon
// \x43 = Rain
// \x44 = Star
// \x45 = Sunny
char getWeatherIcon(String weatherType)
{
 if (weatherType == "Sunny")
		return '\x45'; // Sunny icon
 else if (weatherType == "Cloud")
		return '\x40'; // Cloud icon
 else if (weatherType == "Rain")
		return '\x43'; // Rain icon
 else if (weatherType == "Thunder")
		return '\x43'; // Rain icon (closest match for storm)
 else if (weatherType == "Snow")
		return '\x44'; // Star icon (closest match for snow)
 else if (weatherType == "Drizzle")
		return '\x43'; // Rain icon for drizzle
 else if (weatherType == "Mist")
		return '\x41'; // Cloud with Sun icon (partly cloudy for mist)
 else
		return '\x40'; // Default to cloud icon
}

// Function to get current Jakarta time as string
String getCurrentTimeString()
{
 time_t now = time(NULL);

 // Check if we have valid time (not just since boot)
 if (now < 1000000)
 {
		return "No Time";
 }

 struct tm *timeinfo = localtime(&now);

 // Double check we have valid time info
 if (timeinfo == NULL)
 {
		return "Invalid";
 }

 char timeStr[6];
 sprintf(timeStr, "%02d:%02d", timeinfo->tm_hour, timeinfo->tm_min);
 return String(timeStr);
}

// Function to handle button press and menu switching
void handleButtonPress()
{
 static bool lastButtonState = HIGH;
 bool currentButtonState = digitalRead(BUTTON_PIN);

 // Check for button press (HIGH to LOW transition with debounce)
 if (lastButtonState == HIGH && currentButtonState == LOW)
 {
		unsigned long currentTime = millis();

		if (currentTime - lastButtonPress > BUTTON_DEBOUNCE)
		{
			// Toggle between menu 1 (2FA) and menu 2 (Info)
			currentMenu = (currentMenu == 1) ? 2 : 1;
			displayNeedsUpdate = true;
			lastButtonPress = currentTime;

			Serial.print("Button pressed! Switched to menu: ");
			Serial.println(currentMenu);
		}
 }

 lastButtonState = currentButtonState;
}

void drawBottomBar(int active)
{
 uint16_t x = 0;
 uint16_t h = 25;
 uint16_t y = display.height() - h; // place bar at bottom
 uint16_t w = display.width() / 2;

 // Draw left section (2FA)
 if (active == 1)
 {
		// Active: Black background, white text
		display.fillRect(x, y, w, h, GxEPD_BLACK);
		display.setCursor(10, y + 17);
		display.setTextColor(GxEPD_WHITE);
 }
 else
 {
		// Inactive: White background, black text
		display.fillRect(x, y, w, h, GxEPD_WHITE);
		display.drawRect(x, y, w, h, GxEPD_BLACK); // Add border
		display.setCursor(10, y + 17);
		display.setTextColor(GxEPD_BLACK);
 }
 display.setTextSize(1);
 display.print("1. 2FA");

 // Draw right section (Info)
 if (active == 2)
 {
		// Active: Black background, white text
		display.fillRect(w, y, w, h, GxEPD_BLACK);
		display.setCursor(w + 20, y + 17);
		display.setTextColor(GxEPD_WHITE);
 }
 else
 {
		// Inactive: White background, black text
		display.fillRect(w, y, w, h, GxEPD_WHITE);
		display.drawRect(w, y, w, h, GxEPD_BLACK); // Add border
		display.setCursor(w + 20, y + 17);
		display.setTextColor(GxEPD_BLACK);
 }
 display.setTextSize(1);
 display.print("2. Info");
}

void drawProgressBarPartial(int progress)
{
 int barX = 190;
 int barY = (display.height() / 2) - 20;
 int barWidth = 50;
 int barHeight = 12;
 // define update area only around the bar
 display.setPartialWindow(barX, barY, barWidth, barHeight + 20);

 display.firstPage();
 do
 {
		// Clear inside
		display.fillRect(barX + 1, barY + 1, barWidth - 2, barHeight - 2, GxEPD_WHITE);

		// Fill according to progress
		int fillWidth = (progress * (barWidth - 2)) / 100;
		display.fillRect(barX + 1, barY + 1, fillWidth, barHeight - 2, GxEPD_BLACK);

		// Show percentage text below the bar
		u8g2Fonts.setCursor(barX, barY + barHeight + 10);
		u8g2Fonts.setFont(u8g2_font_6x10_tr);
		u8g2Fonts.printf("%d%%", progress);

 } while (display.nextPage());
}

void draw2FA()
{
 // display.fillScreen(GxEPD_WHITE);
 uint16_t x = 10;
 uint16_t y = display.height() / 2; // place bar at bottom
 uint16_t h = 30;
 uint16_t w = 50;

 // display.fillScreen(GxEPD_WHITE);
 // display.setFullWindow();
 display.firstPage();
 do
 {

		u8g2Fonts.setCursor(x, y - 40);
		// display.setTextColor(GxEPD_BLACK);
		// display.setTextSize(1);
		u8g2Fonts.setFont(u8g2_font_9x15_me);
		u8g2Fonts.print(accounts[currentAccountIndex].name);
		// display.print("Pritunl VPN");

		u8g2Fonts.setCursor(x, y);
		u8g2Fonts.setFont(u8g2_font_fur30_tf);
		u8g2Fonts.print(accounts[currentAccountIndex].currentOTP);
		// display.fillRect(x, y, w, h, GxEPD_BLACK);

		u8g2Fonts.setCursor(x, y + 20);
		u8g2Fonts.setFont(u8g2_font_7x13_tr);
		u8g2Fonts.printf("Previous OTP:  %s", accounts[currentAccountIndex].previousOTP);

		for (int i = 0; i < MAX_ACCOUNTS; i++)
		{
			u8g2Fonts.setCursor(display.width() - 60, 30 + (i * 12));
			u8g2Fonts.setFont(u8g2_font_6x10_tf);
			if (i == currentAccountIndex)
			{
				u8g2Fonts.printf("> %s", accounts[i].name);
			}
			else
			{
				u8g2Fonts.printf("  %s", accounts[i].name);
			}
		}
		drawBottomBar(1); // 2FA is active
 } while (display.nextPage());
}
void changeToNextAccountUseRotary()
{

 currentStateCLK = digitalRead(CLK_PIN);

 if (currentStateCLK != lastStateCLK && currentStateCLK == 1)
 {
		int previousIndex = currentAccountIndex;

		if (digitalRead(DT_PIN) != currentStateCLK)
		{
			// CCW - decrease counter
			rotaryCounter -= 10;
			currentDir = "CCW";
		}
		else
		{
			// CW - increase counter
			rotaryCounter += 10;
			accountCounter += 33.33;
			currentDir = "CW";
		}

		Serial.print("Direction: ");
		Serial.print(currentDir);
		Serial.print(" | Counter: ");
		Serial.println(rotaryCounter);
		Serial.print("| Account Counter: ");
		Serial.println(accountCounter);

		// mark rotary as active
		rotaryActive = true;
		lastRotaryMillis = millis();

		Serial.println(rotaryActive);
		// Check if threshold reached for account change
		if (rotaryCounter <= -THRESHOLD || accountCounter < -100)
		{
			// CCW threshold reached - go UP (next account)
			currentAccountIndex++;
			if (currentAccountIndex >= MAX_ACCOUNTS)
			{
				currentAccountIndex = 0; // Wrap to first account
			}
			rotaryCounter = 0; // Reset counter after account change
			accountCounter = 0;

			Serial.print("CCW (UP) Account changed to: ");
			Serial.println(accounts[currentAccountIndex].name);
		}
		else if (rotaryCounter >= THRESHOLD || accountCounter > 100)
		{
			// CW threshold reached - go DOWN (previous account)
			currentAccountIndex--;
			if (currentAccountIndex < 0)
			{
				currentAccountIndex = MAX_ACCOUNTS - 1; // Wrap to last account
			}
			rotaryCounter = 0; // Reset counter after account change
			accountCounter = 0;

			Serial.print("CW (DOWN) Account changed to: ");
			Serial.println(accounts[currentAccountIndex].name);
		}
 }

 if (rotaryActive && (millis() - lastRotaryMillis > ROTARY_TIMEOUT))
 {
		rotaryActive = false;
		needToRefreshDisplay = true;
		Serial.println("Rotary became inactive after 3s");
 }

 lastStateCLK = currentStateCLK;
}
void setup()
{
 Serial.begin(9600);
 delay(1000); // Give serial time to initialize
 Serial.println("=== ESP32 Starting ===");
 Serial.println("Serial initialized at 115200 baud");

 display.init(115200, false, 50, false);
 pinMode(BUSY_PIN, INPUT_PULLUP);

 pinMode(CLK_PIN, INPUT);
 pinMode(DT_PIN, INPUT);
 pinMode(SW_PIN, INPUT_PULLUP);

 // Read initial state
 lastStateCLK = digitalRead(CLK_PIN);
 pinMode(BUTTON_PIN, INPUT_PULLUP); // Enable button pin
 Serial.println("Initialization,...");
 u8g2Fonts.begin(display);
 Serial.println("U8g2 fonts initialized");
 u8g2Fonts.setForegroundColor(GxEPD_BLACK);
 u8g2Fonts.setBackgroundColor(GxEPD_WHITE);

 // Initialize display
 Serial.println("Display initialized");
 display.setRotation(1); // Landscape orientation
 display.setFont(&FreeMonoBold9pt7b);
 display.setTextColor(GxEPD_BLACK);
 display.setFullWindow();
 display.fillScreen(GxEPD_WHITE);
 pinMode(LED_PIN, OUTPUT);
 // Connect to WiFi
 connectToWiFi();

 // SNTP Setup
 // (Optional) Initialize SNTP
 if (WiFi.status() == WL_CONNECTED)
 {
		Serial.println("Setting up SNTP...");
		sntp_setoperatingmode(SNTP_OPMODE_POLL);
		sntp_setservername(0, NTP_SERVER);
		sntp_init();
 }
 configTzTime(NTP_TIMEZONE, NTP_SERVER);

 // display.drawPaged(draw2FA, 0);

 displayInitialized = true;
}
void displayRefresh()
{
 display.setFullWindow();
 display.fillScreen(GxEPD_WHITE);
}
void generateOTP()
{
 static unsigned long lst = millis();
 static unsigned long lastBlinkTime = 0;
 static bool ledState = false;

 // Only generate new OTP every second
 bool shouldGenerateOTP = (millis() - lst >= 1000);

 if (shouldGenerateOTP)
 {
		lst = millis();

		time_t t = time(NULL);
		if (t < 1000000)
		{
			Serial.println("Not having a stable time yet.. TOTP is not going to work.");
			return;
		}

		// Seed value - as per the QR code; which is in fact a base32 encoded
		// byte array (i.e. it is binary).
		const char *seed = accounts[currentAccountIndex].seed.c_str();
		String *otp = TOTP::currentOTP(seed);

		// Calculate time remaining until next code
		int timeStep = 30; // TOTP typically uses 30-second intervals
		int timeRemaining = timeStep - (t % timeStep);
		Serial.printf("Time remaining for current OTP: %d seconds\n", timeRemaining);

		if (*otp != lastOTP || currentAccountIndex != lastAccountIndex)
		{
			accounts[currentAccountIndex].currentOTP = *otp;
			currentOTP = *otp;
			draw2FA();
			display.hibernate();

			lastOTP = *otp;
			accounts[currentAccountIndex].previousOTP = *otp;
			lastAccountIndex = currentAccountIndex; // track account change
			Serial.println("Display updated with new OTP");
		}
 }

 // Handle LED blinking independently of OTP generation
 time_t t = time(NULL);
 if (t >= 1000000)
 { // Only if we have stable time
		int timeStep = 30;
		int timeRemaining = timeStep - (t % timeStep);

		if (timeRemaining <= 5)
		{
			// Fast warning blink - toggle every 200ms
			if (millis() - lastBlinkTime >= 100)
			{
				ledState = !ledState;
				digitalWrite(LED_PIN, ledState ? HIGH : LOW);
				lastBlinkTime = millis();
			}
		}
		else
		{
			// Turn off LED when not in warning period
			digitalWrite(LED_PIN, LOW);
			ledState = false;
		}
 }
}
void drawInfo()
{
 // display.fillScreen(GxEPD_WHITE);
 uint16_t x = 10;
 uint16_t y = display.height() / 2; // place bar at bottom
 uint16_t h = 30;
 uint16_t w = 50;

 display.firstPage();
 do
 {
		// Display last update time
		u8g2Fonts.setCursor(x, y - 50);
		u8g2Fonts.setFont(u8g2_font_5x7_tf);
		u8g2Fonts.printf("Last update: %s", lastUpdateTime.c_str());

		// Display current weather icon
		u8g2Fonts.setCursor(x, y);
		u8g2Fonts.setFont(u8g2_font_open_iconic_weather_4x_t);
		char weatherIcon = getWeatherIcon(currentWeather.currentWeather);
		u8g2Fonts.print(weatherIcon);

		// Display current temperature
		u8g2Fonts.setCursor(x + 50, y - 10);
		u8g2Fonts.setFont(u8g2_font_fur20_tf);
		if (currentWeather.currentWeather != "No Data" && currentWeather.currentWeather != "Error")
		{
			u8g2Fonts.printf("%.0f°C", currentWeather.currentTemp);
		}
		else
		{
			u8g2Fonts.print("--°C");
		}

		// Display weather type
		u8g2Fonts.setCursor(x + 50, y + 5);
		u8g2Fonts.setFont(u8g2_font_6x10_tf);
		u8g2Fonts.printf("%s", currentWeather.currentWeatherIntensity.c_str());

		// Display next weather change (if any)
		u8g2Fonts.setCursor(display.width() - 80, 30);
		u8g2Fonts.setFont(u8g2_font_6x10_tf);
		if (currentWeather.nextHourTime > 0)
		{
			u8g2Fonts.printf("In %dh:", currentWeather.nextHourTime);
		}
		else
		{
			u8g2Fonts.print("Next 24h:");
		}

		u8g2Fonts.setCursor(display.width() - 80, 45);
		u8g2Fonts.setFont(u8g2_font_open_iconic_weather_1x_t);
		if (currentWeather.nextHourTime > 0)
		{
			char nextIcon = getWeatherIcon(currentWeather.nextHourWeather);
			u8g2Fonts.print(nextIcon);
		}
		else
		{
			u8g2Fonts.print(weatherIcon); // Same as current if no change
		}

		u8g2Fonts.setCursor(display.width() - 65, 45);
		u8g2Fonts.setFont(u8g2_font_6x10_tf);
		if (currentWeather.nextHourTime > 0)
		{
			u8g2Fonts.printf("%.0f°C %s", currentWeather.nextHourTemp, currentWeather.nextHourWeather.c_str());
		}
		else
		{
			u8g2Fonts.print("No change");
		}

		// Display tomorrow's weather
		u8g2Fonts.setCursor(display.width() - 80, 60);
		u8g2Fonts.setFont(u8g2_font_6x10_tf);
		u8g2Fonts.print("Tomorrow:");

		u8g2Fonts.setCursor(display.width() - 80, 75);
		u8g2Fonts.setFont(u8g2_font_open_iconic_weather_1x_t);
		if (currentWeather.tomorrowWeather != "")
		{
			char tomorrowIcon = getWeatherIcon(currentWeather.tomorrowWeather);
			u8g2Fonts.print(tomorrowIcon);
		}
		else
		{
			u8g2Fonts.print('\x40'); // Default cloud icon
		}

		u8g2Fonts.setCursor(display.width() - 65, 75);
		u8g2Fonts.setFont(u8g2_font_6x10_tf);
		if (currentWeather.tomorrowWeather != "")
		{
			u8g2Fonts.printf("%.0f°C %s", currentWeather.tomorrowTemp, currentWeather.tomorrowWeather.c_str());
		}
		else
		{
			u8g2Fonts.print("--°C");
		}

		// Display location
		u8g2Fonts.setCursor(x, y + 25);
		u8g2Fonts.setFont(u8g2_font_7x13_tf);
		u8g2Fonts.print("Tigaraksa, Tangerang");

		drawBottomBar(2); // Info is active
 } while (display.nextPage());
}
void loop()
{
 Serial.println("Looping,...");
 static bool displayInitialized = false;
 static bool weatherFetched = false;

 // Handle button press for menu switching
 handleButtonPress();

 // Fetch weather data periodically (only needed for Info menu)
 unsigned long currentTime = millis();
 if (currentMenu == 2 && (!weatherFetched || (currentTime - lastWeatherUpdate >= WEATHER_UPDATE_INTERVAL)))
 {
		Serial.println("Fetching weather data...");
		currentWeather = get_weather_data();
		lastWeatherUpdate = currentTime;
		lastUpdateTime = getCurrentTimeString();
		weatherFetched = true;
		displayNeedsUpdate = true; // Force display refresh after weather update
 }

 // Update display when needed (menu change or weather update)
 if (!displayInitialized || displayNeedsUpdate)
 {
		if (currentMenu == 1)
		{
			// Show 2FA menu
			generateOTP(); // Update OTP if needed
			draw2FA();
		}
		else if (currentMenu == 2)
		{
			// Show Info menu
			drawInfo();
		}

		displayInitialized = true;
		displayNeedsUpdate = false;
 }

 // Handle rotary encoder and OTP generation for 2FA menu
 if (currentMenu == 1)
 {
		changeToNextAccountUseRotary();
		generateOTP();
 }

 // Add a small delay to prevent excessive CPU usage
 delay(100);
}
