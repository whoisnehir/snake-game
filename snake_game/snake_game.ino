// Snake on an 8x8 LED matrix (direct drive, no driver chip) + analog joystick

const int ROW_PINS[8] = {2, 3, 4, 5, 6, 7, 8, 9};          // HIGH = row active
const int COL_PINS[8] = {10, 11, 12, 13, A2, A3, A4, A5};  // LOW = column active
const int JOY_X = A0;
const int JOY_Y = A1;

const int JOY_LOW = 300;               // below this = pushed one way
const int JOY_HIGH = 700;              // above this = pushed the other way
const unsigned int PIXEL_ON_US = 300;  // how long each lit LED stays on per refresh
const int MAX_LENGTH = 64;

enum Direction { UP, DOWN, LEFT, RIGHT };
enum GameState { WAITING, PLAYING, GAME_OVER };

int snakeRow[MAX_LENGTH];
int snakeCol[MAX_LENGTH];
int snakeLength;
Direction currentDir;
Direction nextDir;
int foodRow;
int foodCol;
GameState state = WAITING;
unsigned long lastMoveTime = 0;
unsigned long gameOverTime = 0;
bool frame[8][8];

// ---------- Display ----------

void clearFrame() {
  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      frame[r][c] = false;
    }
  }
}

// Lights every LED marked in frame, one at a time, very fast (multiplexing)
void refreshDisplay() {
  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      if (frame[r][c]) {
        digitalWrite(ROW_PINS[r], HIGH);
        digitalWrite(COL_PINS[c], LOW);
        delayMicroseconds(PIXEL_ON_US);
        digitalWrite(ROW_PINS[r], LOW);
        digitalWrite(COL_PINS[c], HIGH);
      }
    }
  }
}

// ---------- Input ----------

// Returns true if the joystick is pushed; writes the direction into dir
bool readJoystick(Direction &dir) {
  int x = analogRead(JOY_X);
  int y = analogRead(JOY_Y);

  if (x < JOY_LOW)  { dir = LEFT;  return true; }
  if (x > JOY_HIGH) { dir = RIGHT; return true; }
  if (y < JOY_LOW)  { dir = UP;    return true; }
  if (y > JOY_HIGH) { dir = DOWN;  return true; }
  return false;
}

bool isOpposite(Direction a, Direction b) {
  return (a == UP && b == DOWN) || (a == DOWN && b == UP) ||
         (a == LEFT && b == RIGHT) || (a == RIGHT && b == LEFT);
}

// ---------- Game logic ----------

// Checks the first `count` segments of the snake
bool isOnSnake(int row, int col, int count) {
  for (int i = 0; i < count; i++) {
    if (snakeRow[i] == row && snakeCol[i] == col) {
      return true;
    }
  }
  return false;
}

void placeFood() {
  do {
    foodRow = random(8);
    foodCol = random(8);
  } while (isOnSnake(foodRow, foodCol, snakeLength));
}

void resetGame() {
  snakeLength = 3;
  for (int i = 0; i < snakeLength; i++) {
    snakeRow[i] = 3;
    snakeCol[i] = 2 - i;  // head at column 2, tail at column 0
  }
  currentDir = RIGHT;
  nextDir = RIGHT;
}

// The longer the snake, the faster it moves
unsigned long moveInterval() {
  int interval = 350 - snakeLength * 10;
  return interval < 120 ? 120 : interval;
}

void moveSnake() {
  currentDir = nextDir;

  int newRow = snakeRow[0];
  int newCol = snakeCol[0];
  if (currentDir == UP)    newRow--;
  if (currentDir == DOWN)  newRow++;
  if (currentDir == LEFT)  newCol--;
  if (currentDir == RIGHT) newCol++;

  // Hit a wall
  if (newRow < 0 || newRow > 7 || newCol < 0 || newCol > 7) {
    state = GAME_OVER;
    gameOverTime = millis();
    return;
  }

  bool eating = (newRow == foodRow && newCol == foodCol);

  // Hit itself (the tail moves away unless the snake is eating)
  int checkCount = eating ? snakeLength : snakeLength - 1;
  if (isOnSnake(newRow, newCol, checkCount)) {
    state = GAME_OVER;
    gameOverTime = millis();
    return;
  }

  if (eating && snakeLength < MAX_LENGTH) {
    snakeLength++;
  }

  // Shift every segment one place back, then put the new head in front
  for (int i = snakeLength - 1; i > 0; i--) {
    snakeRow[i] = snakeRow[i - 1];
    snakeCol[i] = snakeCol[i - 1];
  }
  snakeRow[0] = newRow;
  snakeCol[0] = newCol;

  if (eating) {
    placeFood();
  }
}

// ---------- Arduino ----------

void setup() {
  for (int i = 0; i < 8; i++) {
    pinMode(ROW_PINS[i], OUTPUT);
    pinMode(COL_PINS[i], OUTPUT);
    digitalWrite(ROW_PINS[i], LOW);   // all rows off
    digitalWrite(COL_PINS[i], HIGH);  // all columns off
  }
  resetGame();
}

void loop() {
  Direction dir = currentDir;
  bool pushed = readJoystick(dir);

  if (state == WAITING) {
    if (pushed) {
      randomSeed(micros());  // the moment you push is random -> random food
      placeFood();
      if (!isOpposite(dir, currentDir)) {
        nextDir = dir;
      }
      lastMoveTime = millis();
      state = PLAYING;
    }
  } else if (state == PLAYING) {
    if (pushed && !isOpposite(dir, currentDir)) {
      nextDir = dir;
    }
    if (millis() - lastMoveTime >= moveInterval()) {
      lastMoveTime = millis();
      moveSnake();
    }
  } else if (state == GAME_OVER) {
    if (pushed && millis() - gameOverTime > 1000) {
      resetGame();
      state = WAITING;
    }
  }

  // Build the picture
  clearFrame();

  bool showSnake = true;
  if (state == GAME_OVER) {
    showSnake = ((millis() - gameOverTime) / 250) % 2 == 0;  // blink
  }
  if (showSnake) {
    for (int i = 0; i < snakeLength; i++) {
      frame[snakeRow[i]][snakeCol[i]] = true;
    }
  }

  if (state == PLAYING && (millis() / 150) % 2 == 0) {
    frame[foodRow][foodCol] = true;  // food blinks so you can tell it apart
  }

  refreshDisplay();
}