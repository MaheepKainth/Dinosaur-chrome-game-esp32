#include <Arduino.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(19, 18, 14, 27, 26, 25); // RS, EN, D4, D5, D6, D7
byte run1[8] = {
  B00110,
  B01110,
  B00100,
  B01111,
  B00100,
  B01110,
  B01001,
  B10001,
};
byte run2[8] = {
  B00110,
  B01110,
  B00100,
  B11110,
  B00100,
  B01110,
  B10010,
  B10100,
};
byte jump[8] = {
  B01110,
  B01110,
  B00100,
  B11111,
  B00100,
  B11111,
  B10001,
  B00000,
};
byte duck[8] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B01110,
  B00100,
  B11111,
  B10001,
};
byte cactus[8] = {
  B00100,
  B10100,
  B10101,
  B11101,
  B00111,
  B00100,
  B00100,
  B00100,
};
byte birdU[8] = {
  B00001,
  B00111,
  B11110,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
};
byte birdD[8] = {
  B00000,
  B00000,
  B00000,  
  B00001,
  B00111,
  B11110,
  B00000,
  B00000,
};

unsigned long lastFrame = 0;
bool frameToggle = false;

int bp1 = 22;
int bp2 = 23;
bool bv1;
bool bv2;

bool isRunning = true;
bool isJumping = false;
bool isDucking = false;
int score = 0;
void run();
void move();

void moveCactus();
int cactusPos = 15;
unsigned long lastCactus = 0;

void moveBird();
int birdPos = 25;
unsigned long lastBird = 0;

void collision();
void displayScore();

void setup() {
  Serial.begin(115200);
  lcd.begin(16, 2);
  lcd.createChar(0, run1);
  lcd.createChar(1, run2);
  lcd.createChar(2, jump);
  lcd.createChar(3, duck);
  lcd.createChar(4, cactus);
  lcd.createChar(5, birdU);
  lcd.createChar(6, birdD);

  pinMode(bp1, INPUT_PULLUP);
  pinMode(bp2, INPUT_PULLUP);
}

void loop() {

  bv1 = digitalRead(bp1);
  bv2 = digitalRead(bp2);

  move();
  moveCactus();
  moveBird();

  displayScore();
  collision();

}

void run() {
  unsigned long now = millis(); // non-blocking delay
  if (now - lastFrame >= 250) {
    lastFrame = now;
    frameToggle = !frameToggle;
    lcd.setCursor(0, 1);
    lcd.write(byte(frameToggle ? 1 : 0));
  }
}

void move() {
  if (!bv1) { // btn 1 down, write jump man
    isDucking = false;
    isJumping = true;
    isRunning = false;
    lcd.setCursor(0, 0);
    lcd.write(byte(2));
    lcd.setCursor(0, 1);
    if (cactusPos != 0) lcd.print(" "); // ensure cactus isnt deleted
  } else if (!bv2) { // btn 2 down, write duck man
    isDucking = true;
    isJumping = false;
    isRunning = false;
    lcd.setCursor(0, 1);
    lcd.write(byte(3));
    lcd.setCursor(0, 0);
  } else {
    isDucking = false;
    isJumping = false;
    isRunning = true;    
    run();
  }
  if (bv1) {
    lcd.setCursor(0,0);
    lcd.write(" ");
  }
}

void moveCactus() {
  lcd.setCursor(cactusPos+1, 1); // clear previous cactus
  lcd.write(" ");
  lcd.setCursor(cactusPos, 1);
  lcd.write(byte(4));

  unsigned long now = millis(); // non-blocking delay
  if (now - lastCactus >= 300) {
    lastCactus = now;
    --cactusPos;
  }
  if (cactusPos < 0) {
    score++;
    cactusPos = 20;
  }
}

void moveBird() {
  // lower bird
  lcd.setCursor(birdPos+1, 1); // clear previous bird
  lcd.write(" ");
  lcd.setCursor(birdPos, 1);
  lcd.write(byte(5));
  // upper bird
  lcd.setCursor(birdPos+1, 0); // clear previous bird
  lcd.write(" ");
  lcd.setCursor(birdPos, 0);
  lcd.write(byte(6));

  unsigned long now = millis(); // non-blocking delay
  if (now - lastBird >= 300) {
    lastBird = now;
    --birdPos;
  }
  if (birdPos < 0) {
    score++;
    birdPos = 20;
  }
}

void collision() {
  if ((cactusPos == 0 && !isJumping) || (birdPos == 0 && !isDucking)) {
    cactusPos--;
    birdPos--;
    lcd.clear();
    lcd.setCursor(3, 0);
    lcd.write("GAME OVER");
    lcd.setCursor(3, 1);
    lcd.write("Score: ");
    lcd.print(score); // ADD SCORE VARIABLE
    score = -1;
    delay(5000);
    lcd.clear();
  }
}

void displayScore() {
  lcd.setCursor(13,0);
  lcd.print(score);
}