#include <display.h>
#include <string>

#define BOTTOMBAR_HEIGHT 20

void drawBottomBar(const std::string textElements[], size_t size)
{
 display.setCursor(0, BOTTOMBAR_HEIGHT);
 display.setTextColor(GxEPD_WHITE);
 display.setPartialWindow(0, 0, display.width(), BOTTOMBAR_HEIGHT);

 // for (size_t i = 0; i < size; i++)
 // {
 // 	// draw textElements[i]
 // }
}