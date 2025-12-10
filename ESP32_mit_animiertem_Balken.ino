#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1
#define SDA_PIN 8
#define SCL_PIN 10

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Animationsvariable für den Balken
int anim = 0;

void setup() {
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for(;;); // Falls Display nicht gefunden wird, stoppe hier
  }

  display.clearDisplay();
}

void loop() {
  display.clearDisplay();

  // -------- Titel --------
  display.setTextSize(2);                 // Große Schrift
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(32, 24);               // Übernimmt den Offset aus Hallo-Welt
  display.print("ESP32");

  display.setTextSize(1);                 // Untertitel
  display.setCursor(32, 40);              // Passender Offset
  display.print("OLED 64x48");

  // -------- Animierter Balken --------
  int barX = 32;     // passend zum Hallo-Welt-Offset
  int barY = 50;
  int barW = 60;
  int barH = 6;

  display.drawRect(barX, barY, barW, barH, SSD1306_WHITE);

  // Animation: Laufbalken
  int animWidth = (anim % (barW - 4)) + 4;
  display.fillRect(barX + 2, barY + 2, animWidth - 2, barH - 4, SSD1306_WHITE);
  anim++;

  // -------- Linie zur Dekoration --------
 // display.drawLine(0, 32, 63, 32, SSD1306_WHITE);

  display.display();
  delay(80);
}
