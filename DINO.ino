
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int buttonPin = 2;

// Dinosaur character
byte dino[8] = {
  B00111,
  B00101,
  B00111,
  B10110,
  B11111,
  B01110,
  B01010,
  B01010
};

// Cactus character
byte cactus[8] = {
  B00100,
  B00101,
  B10101,
  B10101,
  B11111,
  B00100,
  B00100,
  B00100
};

// Maximum number of obstacle groups
const int MAX_OBSTACLES = 4;

// Obstacle data
int obstacleX[MAX_OBSTACLES];
int obstacleWidth[MAX_OBSTACLES];

bool obstacleActive[MAX_OBSTACLES];

// Game variables
bool started = false;
bool gameOver = false;
bool jumping = false;

int dinoRow = 1;

int score = 0;
int gameSpeed = 300;

int jumpColumns = 0;
int jumpLimit = 0;

unsigned long lastMove = 0;

bool lastButtonState = HIGH;

// Generate an obstacle
void createObstacle(int index, int position) {
  obstacleX[index] = position;
  obstacleWidth[index] = random(1, 4);
  obstacleActive[index] = true;
}

// Find rightmost obstacle
int rightmostObstacle() {
  int rightmost = -100;

  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (obstacleActive[i] && obstacleX[i] > rightmost) {
      rightmost = obstacleX[i];
    }
  }

  return rightmost;
}

// Generate a new obstacle
void spawnObstacle() {
  int freeSlot = -1;

  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (!obstacleActive[i]) {
      freeSlot = i;
      break;
    }
  }

  if (freeSlot == -1) {
    return;
  }

  int rightmost = rightmostObstacle();
  int newPosition;

  if (rightmost == -100) {
    newPosition = 15;
  }
  else {
    // Medium difficulty: larger gaps
    newPosition = rightmost + random(7, 12);
  }

  createObstacle(freeSlot, newPosition);
}

// Select jump distance
void selectJumpDistance() {
  int nearestWidth = 1;
  int nearestDistance = 1000;

  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (obstacleActive[i]) {
      int leftEdge =
        obstacleX[i] - obstacleWidth[i] + 1;

      int distance = leftEdge - 1;

      if (distance >= 0 && distance < nearestDistance) {
        nearestDistance = distance;
        nearestWidth = obstacleWidth[i];
      }
    }
  }

  if (nearestWidth == 1) {
    jumpLimit = 3;
  }
  else if (nearestWidth == 2) {
    jumpLimit = 4;
  }
  else {
    jumpLimit = 5;
  }
}

// Start or restart game
void startGame() {
  score = 0;
  gameSpeed = 300;

  dinoRow = 1;

  jumping = false;
  jumpColumns = 0;

  gameOver = false;
  started = true;

  for (int i = 0; i < MAX_OBSTACLES; i++) {
    obstacleActive[i] = false;
  }

  createObstacle(0, 15);

  lastMove = millis();

  lcd.clear();
}

// Draw game
void drawGame() {
  byte topRow[16];
  byte bottomRow[16];

  for (int i = 0; i < 16; i++) {
    topRow[i] = ' ';
    bottomRow[i] = ' ';
  }

  // Draw all cactus groups
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (!obstacleActive[i]) {
      continue;
    }

    for (int j = 0; j < obstacleWidth[i]; j++) {
      int pos = obstacleX[i] - j;

      if (pos >= 0 && pos < 16) {
        bottomRow[pos] = 2;
      }
    }
  }

  // Draw dinosaur
  if (dinoRow == 0) {
    topRow[1] = 1;
  }
  else {
    bottomRow[1] = 1;
  }

  // Display upper row
  lcd.setCursor(0, 0);

  for (int i = 0; i < 16; i++) {
    if (topRow[i] == 1) {
      lcd.write(byte(0));
    }
    else {
      lcd.print(' ');
    }
  }

  // Display lower row
  lcd.setCursor(0, 1);

  for (int i = 0; i < 16; i++) {
    if (bottomRow[i] == 1) {
      lcd.write(byte(0));
    }
    else if (bottomRow[i] == 2) {
      lcd.write(byte(1));
    }
    else {
      lcd.print(' ');
    }
  }
}

// Game over screen
void showGameOver() {
  gameOver = true;

  lcd.clear();

  lcd.setCursor(3, 0);
  lcd.print("GAME OVER!");

  lcd.setCursor(2, 1);
  lcd.print("SCORE: ");
  lcd.print(score);
}

// Setup
void setup() {
  pinMode(buttonPin, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();

  lcd.createChar(0, dino);
  lcd.createChar(1, cactus);

  randomSeed(analogRead(A0));

  lcd.setCursor(3, 0);
  lcd.print("DINO GAME");

  lcd.setCursor(1, 1);
  lcd.print("PRESS TO START");
}

// Main loop
void loop() {
  bool buttonState = digitalRead(buttonPin);

  bool pressed =
    (buttonState == LOW && lastButtonState == HIGH);

  lastButtonState = buttonState;

  // Button controls
  if (pressed) {
    if (!started || gameOver) {
      startGame();
    }
    else if (!jumping) {
      selectJumpDistance();

      jumping = true;
      jumpColumns = 0;
      dinoRow = 0;
    }
  }

  if (!started || gameOver) {
    return;
  }

  // Increase speed every 4 points
  gameSpeed = 300 - (score / 4) * 20;

  if (gameSpeed < 120) {
    gameSpeed = 120;
  }

  // Main game update
  if (millis() - lastMove >= gameSpeed) {
    lastMove = millis();

    // Move all obstacles
    for (int i = 0; i < MAX_OBSTACLES; i++) {
      if (obstacleActive[i]) {
        obstacleX[i]--;

        // Remove obstacle after leaving LCD
        if (obstacleX[i] < -obstacleWidth[i]) {
          obstacleActive[i] = false;
          score++;
        }
      }
    }

    // Update jump
    if (jumping) {
      jumpColumns++;

      if (jumpColumns >= jumpLimit) {
        jumping = false;
        dinoRow = 1;
      }
    }

    // Check collision with every obstacle
    if (dinoRow == 1) {
      for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (obstacleActive[i]) {
          int leftEdge =
            obstacleX[i] - obstacleWidth[i] + 1;

          if (obstacleX[i] >= 1 && leftEdge <= 1) {
            showGameOver();
            return;
          }
        }
      }
    }

    // Spawn more obstacles
    spawnObstacle();

    // Update LCD
    drawGame();
  }
}
