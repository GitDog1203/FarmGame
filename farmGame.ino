#include <M5Cardputer.h>
#include <M5Unified.h>
#include <Preferences.h>

auto& d = M5Cardputer.Display;

int notes[] = { 196, 0, 262, 294, 165, 196, 0, 131, 0, 165, 196, 0, 262, 220 };
int noteTimes[] = { 300, 100, 200, 200, 400, 300, 100, 300, 100, 200, 300, 100, 200, 400 };
int noteCount = 14;
int currentNote = 0;
unsigned long nextNoteTime = 0;


int day = 1;
bool paused = true;
bool helpOpen = false;
unsigned long lastDayTime = 0;
int coins = 20;
int cursorX = 0;
int cursorY = 0;

bool shopOpen = false;
int shopSel = 0;
const char* cropNames[3] = { "Wheat", "Corn", "Pumpkin" };
int cropCost[3] = { 5, 10, 20 };
int cropDays[3] = { 2, 4, 7 };
int cropSell[3] = { 9, 22, 50 };
int seeds[3] = { 0, 0, 0 };

int bag[3] = { 0, 0, 0 };

int volume = 120;

int plantSel = 0;
int plotCrop[18];
int plotDay[18];

int bobCoins = 0;
int rentAmount = 50;
int yearDays = 120;
bool GameOver = false;

bool waitOrSkip(int ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    M5Cardputer.update();
    if (M5Cardputer.Keyboard.isPressed()) {
      while (M5Cardputer.Keyboard.isPressed()) {
        M5Cardputer.update();
        delay(10);
      }
      return true;
    }
    delay(10);
  }
  return false;
}

void drawSlide1() {
  d.fillScreen(0x8A22);
  d.setTextSize(2);
  d.setTextColor(WHITE);
  d.setCursor(10, 40);
  d.println("Neighbor Bob says");
  d.setCursor(10, 65);
  d.println("your farm is LAME");
}

void drawSlide2() {
  d.fillScreen(0x0340);
  d.fillCircle(185, 40, 20, GREEN);
  d.fillCircle(205, 50, 15, GREEN);
  d.fillCircle(165, 52, 14, GREEN);
  d.fillCircle(150, 75, 4, GREEN);
  d.fillCircle(175, 85, 4, GREEN);
  d.fillCircle(200, 78, 4, GREEN);
  d.fillRect(195, 95, 24, 32, 0x8410);
  d.fillRect(202, 87, 10, 8, 0x8410);
  d.setTextSize(2);
  d.setTextColor(WHITE);
  d.setCursor(10, 15);
  d.println("Bob sprays");
  d.setCursor(10, 40);
  d.println("BAD pesticides");
  d.setCursor(10, 65);
  d.println("everywhere.");
}

void drawSlide3() {
  d.fillScreen(0x867D);
  d.fillCircle(200, 30, 18, YELLOW);
  d.fillRect(0, 100, 240, 35, GREEN);
  d.fillRect(117, 70, 6, 30, 0x0340);
  d.fillEllipse(102, 66, 16, 8, GREEN);
  d.fillEllipse(138, 66, 16, 8, GREEN);
  d.fillEllipse(120, 102, 22, 6, 0x8A22);
  d.setTextSize(2);
  d.setTextColor(BLACK);
  d.setCursor(10, 15);
  d.println("Prove him wrong:");
  d.setCursor(10, 40);
  d.println("make more than him");
  d.setCursor(10, 65);
  d.println("in ONE YEAR");
}

void drawSlide4() {
  d.fillScreen(0x867D);
  d.fillCircle(210, 25, 15, YELLOW);
  d.fillRect(0, 95, 240, 40, 0x8A22);
  d.fillCircle(40, 105, 6, GREEN);
  d.fillCircle(90, 105, 6, GREEN);
  d.fillCircle(140, 105, 6, GREEN);
  d.fillCircle(190, 105, 6, GREEN);
  d.fillCircle(65, 122, 6, GREEN);
  d.fillCircle(115, 122, 6, GREEN);
  d.fillCircle(165, 122, 6, GREEN);
  d.setTextSize(2);
  d.setTextColor(BLACK);
  d.setCursor(10, 15);
  d.println("Plant. Water.");
  d.setCursor(10, 40);
  d.println("Harvest.");
  d.setCursor(10, 65);
  d.println("Beat Bob.");
}

void drawSlide5() {
  d.fillScreen(0x0340);
  d.setTextSize(2);
  d.setTextColor(YELLOW);
  d.setCursor(10, 8);
  d.print("HOW TO PLAY");
  d.setTextSize(1);
  d.setTextColor(WHITE);
  d.setCursor(10, 38);
  d.print("Arrows Move, OK plant / harvest");
  d.setCursor(10, 53);
  d.print("s: shop open / close (Buy and Sell)");
  d.setCursor(10, 68);
  d.print("p: pause - plant while paused");
  d.setCursor(10, 83);
  d.print("Tax Collector: -50 every 30 days");
  d.setCursor(10, 98);
  d.print("Most coins at day 120 WINS!");
}

void playIntro() {
  drawSlide1();
  waitOrSkip(5000);
  drawSlide2();
  waitOrSkip(5000);
  drawSlide3();
  waitOrSkip(5000);
  drawSlide4();
  waitOrSkip(5000);
  drawSlide5();
  waitOrSkip(10000);
}

void playMusic() {
  if (millis() >= nextNoteTime) {
    int freq = notes[currentNote];
    int len = noteTimes[currentNote];
    if (freq > 0) {
      M5Cardputer.Speaker.tone(freq, len);
    }
    nextNoteTime = millis() + len;
    currentNote = currentNote + 1;
    if (currentNote >= noteCount) {
      currentNote = 0;
    }
  }
}
void drawCrop(int x, int y, int crop, int age) {
  bool ready = age >= cropDays[crop];
  if (age == 0) {
    d.fillEllipse(x + 9, y + 20, 3, 2, 0xCD91);
    d.fillEllipse(x + 15, y + 22, 3, 2, 0xCD91);
    d.fillEllipse(x + 21, y + 20, 3, 2, 0xCD91);
    return;
  }
  if (!ready) {
    d.fillRect(x + 14, y + 18, 2, 8, GREEN);
    d.fillEllipse(x + 11, y + 16, 4, 2, GREEN);
    d.fillEllipse(x + 19, y + 16, 4, 2, GREEN);
    return;
  }
  if (crop == 0) {
    d.fillRect(x + 7, y + 8, 2, 18, YELLOW);
    d.fillRect(x + 14, y + 6, 2, 20, YELLOW);
    d.fillRect(x + 21, y + 8, 2, 18, YELLOW);
    d.fillCircle(x + 8, y + 7, 3, YELLOW);
    d.fillCircle(x + 15, y + 7, 3, YELLOW);
    d.fillCircle(x + 22, y + 7, 3, YELLOW);
  }
  if (crop == 1) {
    d.fillRect(x + 14, y + 6, 3, 20, GREEN);
    d.fillEllipse(x + 15, y + 15, 4, 7, YELLOW);
    d.fillEllipse(x + 8, y + 20, 5, 2, GREEN);
    d.fillEllipse(x + 22, y + 20, 5, 2, GREEN);
  }
  if (crop == 2) {
    d.fillCircle(x + 15, y + 19, 9, ORANGE);
    d.fillRect(x + 14, y + 7, 3, 5, GREEN);
  }
}
void drawFarm() {
  d.fillScreen(0x2C45);
  d.fillRect(0, 0, 240, 16, 0x0340);
  d.setTextSize(1);
  d.setTextColor(WHITE);
  d.setCursor(4, 4);
  d.print("Day ");
  d.print(day);
  d.print("/");
  d.print(yearDays);
  d.print("  Coins ");
  d.print(coins);
  d.setTextColor(RED);
  d.print("  Bob ");
  d.print(bobCoins);
  d.setTextColor(WHITE);
  d.print(" h: help");

  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 6; col++) {
      int x = 15 + col * 35;
      int y = 30 + row * 35;
      int idx = row * 6 + col;
      d.fillRect(x, y, 30, 30, 0x8A22);
      d.drawRect(x, y, 30, 30, 0x5A20);
      if (plotCrop[idx] >= 0) {
        int age = day - plotDay[idx];
        drawCrop(x, y, plotCrop[idx], age);
      }
    }
  }

  int cx = 15 + cursorX * 35;
  int cy = 30 + cursorY * 35;
  d.drawRect(cx, cy, 30, 30, YELLOW);
  d.drawRect(cx + 1, cy + 1, 28, 28, YELLOW);
  d.setTextSize(1);
  d.setCursor(3, 125);
  d.print(cropNames[plantSel]);
  d.print(" x");
  d.print(seeds[plantSel]);
  d.print(" Bag x");
  d.print(bag[0] + bag[1] + bag[2]);

  if (day & 30 == 0) {
    d.fillRect(40, 45, 160, 32, RED);
    d.setTextSize(1);
    d.setTextColor(WHITE);
    d.setCursor(78, 52);
    d.print("TAX COLLECTOR!");
    d.setCursor(93, 64);
    d.print("-");
    d.print(rentAmount);
    d.print(" coins");
  }

  if (paused) {
    d.setTextColor(CYAN);
    d.drawRect(0, 0, 240, 135, CYAN);
    d.drawRect(1, 1, 238, 133, CYAN);
    d.drawRect(2, 2, 236, 131, CYAN);
    d.setTextSize(2);
    d.setCursor(80, 60);
    d.print("PAUSED");
    d.setTextColor(WHITE);
  }
}

void drawShop() {
  d.fillScreen(BLACK);
  d.setTextSize(2);
  d.setTextColor(WHITE);
  d.setCursor(10, 5);
  d.print("SHOP Coins ");
  d.print(coins);
  d.setTextSize(1);
  for (int i = 0; i < 3; i++) {
    int y = 35 + i * 20;
    if (i == shopSel) {
      d.drawRect(5, y - 3, 230, 14, YELLOW);
    }
    d.setCursor(10, y);
    d.print(cropNames[i]);
    d.print("  $");
    d.print(cropCost[i]);
    d.print("  ");
    d.print(cropDays[i]);
    d.print("d  sell ");
    d.print(cropSell[i]);
    d.print("  x");
    d.print(seeds[i]);
  }
  int bagValue = bag[0] * cropSell[0] + bag[1] * cropSell[1] + bag[2] * cropSell[2];
  if (shopSel == 3) {
    d.drawRect(5, 92, 230, 14, YELLOW);
  }
  d.setCursor(10, 95);
  d.setTextColor(YELLOW);
  d.print("SELL BAG +");
  d.print(bagValue);
  d.print(" coins");
  d.setTextColor(WHITE);
}

void drawHelp() {
  auto& d = M5Cardputer.Display;
  d.fillScreen(BLACK);
  d.setTextSize(2);
  d.setTextColor(YELLOW);
  d.setCursor(50, 5);
  d.print("How To Play");
  d.setTextSize(1);
  d.setTextColor(WHITE);
  d.setCursor(10, 30);
  d.print("Arrows: move cursor");
  d.setCursor(10, 43);
  d.print("OK: plant / buy / harvest");
  d.setCursor(10, 56);
  d.print("c: change seed");
  d.setCursor(10, 69);
  d.print("s: shop open / close");
  d.setCursor(10, 82);
  d.print("p: pause time");
  d.setCursor(10, 95);
  d.print("- / = : Volume");
  d.setCursor(10, 108);
  d.print("h: close help");
}

void drawEnd() {
  d.fillScreen(0x867D);
  d.fillCircle(210, 25, 15, YELLOW);
  d.fillRect(0, 95, 240, 40, GREEN);
  d.setTextSize(2);
  d.setTextColor(BLACK);
  d.setCursor(10, 15);
  if (coins > bobCoins) {
    d.print("YOU BEAT BOB");
  } else {
    d.print("Bob wins...");
  }
  d.setTextSize(1);
  d.setCursor(10, 45);
  d.print("You: ");
  d.print(coins);
  d.print(" coins");
  d.setTextColor(RED);
  d.setCursor(10, 58);
  d.print("Bob: ");
  d.print(bobCoins);
  d.print(" coins");
  d.setTextColor(BLACK);
  d.setCursor(10, 75);
  d.print("Press any key to play again.");
}

void resetGame() {
  day = 1;
  coins = 20;
  bobCoins = 0;
  cursorX = 0;
  cursorY = 0;
  shopOpen = false;
  helpOpen = false;
  paused = true;
  plantSel = 0;
  shopSel = 0;
  GameOver = false;
  for (int i; i < 3; i++) {
    seeds[i] = 0;
    bag[i] = 0;
  }
  for (int i = 0; i < 18; i++) {
    plotCrop[i] = -1;
    plotDay[i] = 0;
  }
  drawFarm();
}

void setup() {
  for (int i = 0; i < 18; i++) {
    plotCrop[i] = -1;
    plotDay[i] = 0;
  }
  M5Cardputer.begin();
  M5Cardputer.Speaker.setVolume(volume);
  playIntro();
  drawFarm();
}


void loop() {
  playMusic();
  if (GameOver) {
    M5Cardputer.update();
    if (M5Cardputer.Keyboard.isChange() && M5Cardputer.Keyboard.isPressed()) {
      resetGame();
    }
    return;
  }
  if (!paused && !shopOpen && !helpOpen && !GameOver && millis() - lastDayTime >= 2000) {
    day = day + 1;
    lastDayTime = millis();
    bobCoins = bobCoins + 5;
    if (day & 30 == 0) {
      coins = coins - rentAmount;
    }
    if (day >= yearDays) {
      GameOver = true;
      coins = coins + bag[0] * cropSell[0] + bag[1] * cropSell[1] + bag[2] * cropSell[2];
      drawEnd();
    } else {
      drawFarm();
    }
  }
  M5Cardputer.update();
  if (M5Cardputer.Keyboard.isChange() && M5Cardputer.Keyboard.isPressed()) {
    Keyboard_Class::KeysState status = M5Cardputer.Keyboard.keysState();
    for (auto i : status.word) {

      if (shopOpen) {
        if (i == ';' && shopSel > 0) shopSel--;
        if (i == '.' && shopSel < 3) shopSel++;
        if (i == 's') shopOpen = false;

      } else {

        if (i == ';' && cursorY > 0) cursorY--;
        if (i == '.' && cursorY < 2) cursorY++;
        if (i == ',' && cursorX > 0) cursorX--;
        if (i == '/' && cursorX < 5) cursorX++;
        if (i == 's') shopOpen = true;
        if (i == 'c') {
          plantSel = plantSel + 1;
          if (plantSel > 2) plantSel = 0;
        }
        if (i == 'n') lastDayTime = millis() - 2000;
      }

      if (i == '=') {
        volume = volume + 15;
        if (volume > 255) volume = 255;
        M5Cardputer.Speaker.setVolume(volume);
      }
      if (i == '-') {
        volume = volume - 15;
        if (volume < 0) volume = 0;
        M5Cardputer.Speaker.setVolume(volume);
      }

      if (i == 'p') {
        paused = !paused;
        lastDayTime = millis();
      }
      if (i == 'h') helpOpen = !helpOpen;
    }

    if (status.enter && shopOpen) {
      if (shopSel == 3) {
        coins = coins + bag[0] * cropSell[0] + bag[1] * cropSell[1] + bag[2] * cropSell[2];
        bag[0] = 0;
        bag[1] = 0;
        bag[2] = 0;
      } else if (coins >= cropCost[shopSel]) {
        coins = coins - cropCost[shopSel];
        seeds[shopSel] = seeds[shopSel] + 1;
      }
    }

    if (status.enter && !shopOpen) {
      int idx = cursorY * 6 + cursorX;
      if (plotCrop[idx] >= 0 && day - plotDay[idx] >= cropDays[plotCrop[idx]]) {
        bag[plotCrop[idx]] = bag[plotCrop[idx]] + 1;
        plotCrop[idx] = -1;
      } else if (plotCrop[idx] == -1 && seeds[plantSel] > 0) {
        plotCrop[idx] = plantSel;
        plotDay[idx] = day;
        seeds[plantSel] = seeds[plantSel] - 1;
      }
    }
    if (helpOpen) {
      drawHelp();
    } else if (shopOpen) {
      drawShop();
    } else {
      drawFarm();
    }
  }
}