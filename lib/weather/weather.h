#include <HTTPClient.h>
#include <ArduinoJson.h>

// Use the 3.0 OneCall API (since it's working)
const char *serverName = "https://api.openweathermap.org/data/3.0/onecall?lat={lat}&lon={lon}&exclude=minutely,alerts&appid={API key}&units=metric";

#ifndef OPENWEATHER_API_KEY
#define OPENWEATHER_API_KEY "your_api_key_here"
#endif

#ifndef WEATHER_LAT
#define WEATHER_LAT "0.0"
#endif

#ifndef WEATHER_LON
#define WEATHER_LON "0.0"
#endif

const char *apiKey = OPENWEATHER_API_KEY;
const char *lat = WEATHER_LAT;
const char *lon = WEATHER_LON;

// Weather data structure
struct WeatherData
{
 float currentTemp;
 String currentWeather;
 String currentWeatherIntensity; // "Light", "Moderate", "Heavy", "11-25%", etc.
 String currentIcon;													// Store icon code (like "10d")
 float nextHourTemp;
 String nextHourWeather;
 String nextHourWeatherIntensity;
 String nextHourIcon;
 int nextHourTime; // hours from now when weather changes
 float tomorrowTemp;
 String tomorrowWeather;
 String tomorrowWeatherIntensity;
 String tomorrowIcon;
};

// Get weather intensity/percentage based on specific weather ID
String getWeatherIntensity(int weatherId)
{
 // Group 2xx: Thunderstorm intensities
 if (weatherId == 200)
		return "Light Rain";
 else if (weatherId == 201)
		return "Rain";
 else if (weatherId == 202)
		return "Heavy Rain";
 else if (weatherId == 210)
		return "Light";
 else if (weatherId == 211)
		return "Moderate";
 else if (weatherId == 212)
		return "Heavy";
 else if (weatherId == 221)
		return "Ragged";
 else if (weatherId == 230)
		return "Light Drizzle";
 else if (weatherId == 231)
		return "Drizzle";
 else if (weatherId == 232)
		return "Heavy Drizzle";

 // Group 3xx: Drizzle intensities
 else if (weatherId == 300)
		return "Light";
 else if (weatherId == 301)
		return "Moderate";
 else if (weatherId == 302)
		return "Heavy";
 else if (weatherId == 310)
		return "Light Rain";
 else if (weatherId == 311)
		return "Rain";
 else if (weatherId == 312)
		return "Heavy Rain";
 else if (weatherId == 313)
		return "Shower Rain";
 else if (weatherId == 314)
		return "Heavy Shower";
 else if (weatherId == 321)
		return "Shower";

 // Group 5xx: Rain intensities
 else if (weatherId == 500)
		return "Light";
 else if (weatherId == 501)
		return "Moderate";
 else if (weatherId == 502)
		return "Heavy";
 else if (weatherId == 503)
		return "Very Heavy";
 else if (weatherId == 504)
		return "Extreme";
 else if (weatherId == 511)
		return "Freezing";
 else if (weatherId == 520)
		return "Light Shower";
 else if (weatherId == 521)
		return "Shower";
 else if (weatherId == 522)
		return "Heavy Shower";
 else if (weatherId == 531)
		return "Ragged Shower";

 // Group 6xx: Snow intensities
 else if (weatherId == 600)
		return "Light";
 else if (weatherId == 601)
		return "Moderate";
 else if (weatherId == 602)
		return "Heavy";
 else if (weatherId == 611)
		return "Sleet";
 else if (weatherId == 612)
		return "Light Sleet";
 else if (weatherId == 613)
		return "Shower Sleet";
 else if (weatherId == 615)
		return "Light Rain+Snow";
 else if (weatherId == 616)
		return "Rain+Snow";
 else if (weatherId == 620)
		return "Light Shower";
 else if (weatherId == 621)
		return "Shower";
 else if (weatherId == 622)
		return "Heavy Shower";

 // Group 80x: Cloud coverage percentages
 else if (weatherId == 801)
		return "Few clouds";
 else if (weatherId == 802)
		return "Scattered clouds";
 else if (weatherId == 803)
		return "Broken clouds";
 else if (weatherId == 804)
		return "Overcast clouds";

 // Group 800: Clear
 else if (weatherId == 800)
		return "Clear";

 // Default
 return "Unknown";
}

// Convert weather ID to simplified weather type using correct OpenWeatherMap IDs
String getWeatherType(int weatherId)
{
 // Group 2xx: Thunderstorm (200-232)
 if (weatherId >= 200 && weatherId <= 232)
 {
		return "Thunder";
 }
 // Group 3xx: Drizzle (300-321)
 else if (weatherId >= 300 && weatherId <= 321)
 {
		return "Drizzle";
 }
 // Group 5xx: Rain (500-531)
 else if (weatherId >= 500 && weatherId <= 531)
 {
		return "Rain";
 }
 // Group 6xx: Snow (600-622)
 else if (weatherId >= 600 && weatherId <= 622)
 {
		return "Snow";
 }
 // Group 7xx: Atmosphere (701-781)
 else if (weatherId >= 701 && weatherId <= 781)
 {
		if (weatherId == 701)
			return "Mist"; // mist
		else if (weatherId == 711)
			return "Smoke"; // smoke
		else if (weatherId == 721)
			return "Haze"; // haze
		else if (weatherId == 741)
			return "Fog"; // fog
		else
			return "Mist"; // Default for other atmospheric conditions
 }
 // Group 800: Clear (800)
 else if (weatherId == 800)
 {
		return "Sunny";
 }
 // Group 80x: Clouds (801-804)
 else if (weatherId >= 801 && weatherId <= 804)
 {
		return "Cloud";
 }
 return "Unknown";
}

// Find next different weather in hourly forecast
void findNextWeatherChange(JsonArray hourly, String currentWeather, WeatherData &weather)
{
 weather.nextHourTime = -1; // Default: no change found

 for (int i = 0; i < hourly.size() && i < 24; i++)
 { // Check next 24 hours
		JsonObject hour = hourly[i];
		JsonObject hourWeatherObj = hour["weather"][0];
		int weatherId = hourWeatherObj["id"];
		String hourWeather = getWeatherType(weatherId);

		if (hourWeather != currentWeather)
		{
			weather.nextHourTemp = hour["temp"];
			weather.nextHourWeather = hourWeather;
			weather.nextHourWeatherIntensity = getWeatherIntensity(weatherId);
			weather.nextHourIcon = hourWeatherObj["icon"].as<String>();
			weather.nextHourTime = i + 1; // Hours from now
			break;
		}
 }
}

WeatherData parseWeatherData(String payload)
{
 WeatherData weather;

 // Create JSON document
 JsonDocument doc; // Use JsonDocument instead of deprecated DynamicJsonDocument
 DeserializationError error = deserializeJson(doc, payload);

 if (error)
 {
		Serial0.print("JSON parse error: ");
		Serial0.println(error.c_str());
		weather.currentWeather = "Error";
		return weather;
 }

 // Parse current weather
 JsonObject current = doc["current"];
 weather.currentTemp = current["temp"];
 JsonObject currentWeatherObj = current["weather"][0];
 int currentWeatherId = currentWeatherObj["id"];
 weather.currentWeather = getWeatherType(currentWeatherId);
 weather.currentWeatherIntensity = getWeatherIntensity(currentWeatherId);
 weather.currentIcon = currentWeatherObj["icon"].as<String>();

 // Parse hourly forecast
 JsonArray hourly = doc["hourly"];
 findNextWeatherChange(hourly, weather.currentWeather, weather);

 // Parse tomorrow's weather (from daily forecast)
 JsonArray daily = doc["daily"];
 if (daily.size() > 1)
 {
		JsonObject tomorrow = daily[1]; // Index 0 is today, 1 is tomorrow
		weather.tomorrowTemp = tomorrow["temp"]["day"];
		JsonObject tomorrowWeatherObj = tomorrow["weather"][0];
		int tomorrowWeatherId = tomorrowWeatherObj["id"];
		weather.tomorrowWeather = getWeatherType(tomorrowWeatherId);
		weather.tomorrowWeatherIntensity = getWeatherIntensity(tomorrowWeatherId);
		weather.tomorrowIcon = tomorrowWeatherObj["icon"].as<String>();
 }

 return weather;
}

WeatherData get_weather_data()
{
 WeatherData weather;
 weather.currentWeather = "No Data";

 if (WiFi.status() == WL_CONNECTED)
 {
		HTTPClient http;

		String serverPath = String(serverName);
		serverPath.replace("{lat}", lat);
		serverPath.replace("{lon}", lon);
		serverPath.replace("{API key}", apiKey);

		Serial0.println("Requesting weather data...");

		http.begin(serverPath.c_str());
		int httpResponseCode = http.GET();

		if (httpResponseCode > 0)
		{
			String payload = http.getString();
			Serial0.print("HTTP Response Code: ");
			Serial0.println(httpResponseCode);

			if (httpResponseCode == 200)
			{
				weather = parseWeatherData(payload);

				// Print parsed weather data
				Serial0.println("=== WEATHER DATA ===");
				Serial0.print("Current: ");
				Serial0.print(weather.currentTemp, 1);
				Serial0.print("°C, ");
				Serial0.print(weather.currentWeather);
				Serial0.print(" (");
				Serial0.print(weather.currentWeatherIntensity);
				Serial0.println(")");

				if (weather.nextHourTime > 0)
				{
					Serial0.print("Next Change (in ");
					Serial0.print(weather.nextHourTime);
					Serial0.print("h): ");
					Serial0.print(weather.nextHourTemp, 1);
					Serial0.print("°C, ");
					Serial0.print(weather.nextHourWeather);
					Serial0.print(" (");
					Serial0.print(weather.nextHourWeatherIntensity);
					Serial0.println(")");
				}
				else
				{
					Serial0.println("No weather change in next 24h");
				}

				Serial0.print("Tomorrow: ");
				Serial0.print(weather.tomorrowTemp, 1);
				Serial0.print("°C, ");
				Serial0.print(weather.tomorrowWeather);
				Serial0.print(" (");
				Serial0.print(weather.tomorrowWeatherIntensity);
				Serial0.println(")");
				Serial0.println("==================");
			}
		}
		else
		{
			Serial0.print("HTTP Error: ");
			Serial0.println(httpResponseCode);
		}
		http.end();
 }
 else
 {
		Serial0.println("WiFi Disconnected");
 }

 return weather;
}