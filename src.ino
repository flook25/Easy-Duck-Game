#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>


#define TFT_CS     10
#define TFT_RST     8
#define TFT_DC      7
#define BUTTON_KO   5

/#define ST77XX_DARKGREEN 0x03E0  
#define ST77XX_DARKGREY  0x4A49  /
// เรียกใช้งานหน้าจอ ST7789
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);


#define ______ ST77XX_CYAN     
#define YELLOW ST77XX_YELLOW
#define ORANGE ST77XX_ORANGE
#define BLACK  ST77XX_BLACK
#define WHITE  ST77XX_WHITE

const uint16_t duckSprite[144] PROGMEM = {
  ______,______,______,YELLOW,YELLOW,YELLOW,YELLOW,______,______,______,______,______,
  ______,______,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,______,______,______,______,
  ______,YELLOW,YELLOW,YELLOW,YELLOW,BLACK,WHITE,YELLOW,YELLOW,______,______,______,
  ______,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,______,______,______,
  ______,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,ORANGE,ORANGE,ORANGE,______,______,
  ______,______,YELLOW,YELLOW,YELLOW,YELLOW,ORANGE,ORANGE,ORANGE,ORANGE,ORANGE,______,
  YELLOW,YELLOW,______,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,______,______,______,
  YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,______,______,
  ______,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,______,______,
  ______,______,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,______,______,______,
  ______,______,______,YELLOW,YELLOW,YELLOW,YELLOW,YELLOW,______,______,______,______,
  ______,______,______,______,______,______,______,______,______,______,______,______
};


int birdY = 120;
int birdX = 50;
int spriteSize = 12; 
float gravity = 0.55;
float velocity = 0;
float jump = -5.2;

int pipeX = 320;
int pipeWidth = 40;
int pipeGap = 75;      
int pipeHeight = 85;   
int pipeType = 0;      

int score = 0;
bool gameOver = true;

void setup() {
  pinMode(BUTTON_KO, INPUT_PULLUP);
  tft.init(240, 320, SPI_MODE2); 
  tft.setRotation(1);             
  tft.writeCommand(0x21); 
  showStartScreen();
}

void loop() {
  if (gameOver) {
    if (digitalRead(BUTTON_KO) == LOW) {
      resetGame();
    }
    delay(50);
    return;
  }

  if (digitalRead(BUTTON_KO) == LOW) {
    velocity = jump; 
  }
  
  velocity += gravity;
  int oldBirdY = birdY;
  birdY += velocity;

  if (birdY > 220) birdY = 220;
  if (birdY < 5) birdY = 5;

  int oldPipeX = pipeX;
  pipeX -= 5; 

  if (pipeX < -pipeWidth) {
    pipeX = 320;
    pipeType = random(0, 2); 
    score++;
  }

  if (pipeX < (birdX + spriteSize) && (pipeX + pipeWidth) > birdX) {
    if (pipeType == 0 && birdY < pipeHeight) gameOver = true;
    if (pipeType == 1 && birdY > (240 - pipeHeight - spriteSize)) gameOver = true;
  }

  if (gameOver) {
    showGameOverScreen();
    return;
  }

  // เคลื่อนย้ายและเรนเดอร์กราฟิก
  tft.fillRect(birdX, oldBirdY, spriteSize, spriteSize, ST77XX_CYAN);
  tft.drawRGBBitmap(birdX, birdY, (uint16_t *)duckSprite, spriteSize, spriteSize);

  if (pipeType == 0) {
    tft.fillRect(oldPipeX + pipeWidth, 0, 6, pipeHeight, ST77XX_CYAN); 
    tft.fillRect(pipeX, 0, pipeWidth, pipeHeight, ST77XX_GREEN);       
    tft.drawRect(pipeX, 0, pipeWidth, pipeHeight, ST77XX_DARKGREEN);   
  } else {
    tft.fillRect(oldPipeX + pipeWidth, 240 - pipeHeight, 6, pipeHeight, ST77XX_CYAN);
    tft.fillRect(pipeX, 240 - pipeHeight, pipeWidth, pipeHeight, ST77XX_GREEN);
    tft.drawRect(pipeX, 240 - pipeHeight, pipeWidth, pipeHeight, ST77XX_DARKGREEN);
  }

  tft.fillRect(110, 10, 40, 25, ST77XX_CYAN);
  tft.setCursor(120, 12);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.print(score);

  delay(18); 
}

void showStartScreen() {
  tft.fillScreen(ST77XX_CYAN);
  
  tft.fillCircle(60, 50, 20, ST77XX_WHITE);
  tft.fillCircle(80, 45, 25, ST77XX_WHITE);
  tft.fillCircle(100, 50, 20, ST77XX_WHITE);
  
  tft.fillRoundRect(25, 105, 270, 75, 10, ST77XX_WHITE);
  tft.drawRoundRect(23, 103, 274, 79, 12, ST77XX_YELLOW);
  
  tft.setCursor(55, 115);
  tft.setTextColor(ST77XX_ORANGE);
  tft.setTextSize(3);
  tft.print("DUCK GAME");
  
  tft.setCursor(65, 153);
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(1);
  tft.print("PRESS [KO BUTTON] TO FLAP & START");
}

void showGameOverScreen() {
  tft.fillRoundRect(40, 60, 240, 120, 8, ST77XX_WHITE);
  tft.drawRoundRect(38, 58, 244, 124, 10, ST77XX_RED);
  
  tft.setCursor(85, 75);
  tft.setTextColor(ST77XX_RED);
  tft.setTextSize(3);
  tft.print("GAME OVER");
  
  tft.setCursor(105, 115);
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(2);
  tft.print("Score: ");
  tft.print(score);
  
  tft.setCursor(75, 150);
  tft.setTextColor(ST77XX_DARKGREY);
  tft.setTextSize(1);
  tft.print("PRESS KO TO TRY AGAIN");
}

void resetGame() {
  birdY = 120;
  velocity = 0;
  pipeX = 320;
  score = 0;
  gameOver = false;
  tft.fillScreen(ST77XX_CYAN); 
}
