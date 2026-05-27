const int buttonRPin = 2;
const int buttonLPin = 12; // muda para 13 se o botão esquerdo estiver no pin 13

const int ledPins[9] = {3, 4, 5, 6, 7, 8, 9, 10, 11};
//                    L1 L2 L3 L4 L5 L6 L7 L8 L9

int currentLed = 4; // começa no L5, porque arrays começam em 0

const int numLeds = 9;

// Debounce
const unsigned long debounceDelay = 20;

// Botão da direita
bool buttonRState = HIGH;
bool lastButtonRState = HIGH;
bool stableButtonRState = HIGH;
unsigned long lastDebounceRTime = 0;

// Botão da esquerda
bool buttonLState = HIGH;
bool lastButtonLState = HIGH;
bool stableButtonLState = HIGH;
unsigned long lastDebounceLTime = 0;

// Estado do jogo
bool gameEnded = false;

int winner = 0;
// winner = 0  -> ninguém ganhou
// winner = -1 -> jogador da direita ganhou
// winner = 1  -> jogador da esquerda ganhou

// Efeito inicial/final
unsigned long effectPreviousTime = 0;
const unsigned long startEffectInterval = 250;
const unsigned long endEffectInterval = 120;

int effectStep = 0;
bool doingStartEffect = true;
bool doingEndEffect = false;

// Sequências finais
const int rightWinSequence[7] = {0, 1, 2, 3, 2, 1, 0}; // L1, L2, L3, L4, L3, L2, L1
const int leftWinSequence[7]  = {8, 7, 6, 5, 6, 7, 8}; // L9, L8, L7, L6, L7, L8, L9

void setup() {
  pinMode(buttonRPin, INPUT_PULLUP);
  pinMode(buttonLPin, INPUT_PULLUP);

  for (int i = 0; i < numLeds; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  turnAllLedsOff();

  // começa o efeito inicial
  effectPreviousTime = millis();
  effectStep = 0;
  turnAllLedsOn();
}

void loop() {
  if (doingStartEffect == true) {
    runStartEffect();
    return;
  }

  if (doingEndEffect == true) {
    runEndEffect();
    return;
  }

  if (gameEnded == true) {
    return;
  }

  // Lê os botões
  buttonRState = digitalRead(buttonRPin);
  buttonLState = digitalRead(buttonLPin);

  bool rightClick = checkButtonR();
  bool leftClick = checkButtonL();

  // Se os dois carregarem exatamente ao mesmo tempo, ignora
  if (rightClick == true && leftClick == true) {
    return;
  }

  if (rightClick == true) {
    moveRight();
  }

  if (leftClick == true) {
    moveLeft();
  }
}

bool checkButtonR() {
  bool clicked = false;

  if (buttonRState != lastButtonRState) {
    lastDebounceRTime = millis();
  }

  if ((millis() - lastDebounceRTime) >= debounceDelay) {
    if (buttonRState != stableButtonRState) {
      stableButtonRState = buttonRState;

      // Com INPUT_PULLUP, pressionado = LOW
      if (stableButtonRState == LOW) {
        clicked = true;
      }
    }
  }

  lastButtonRState = buttonRState;

  return clicked;
}

bool checkButtonL() {
  bool clicked = false;

  if (buttonLState != lastButtonLState) {
    lastDebounceLTime = millis();
  }

  if ((millis() - lastDebounceLTime) >= debounceDelay) {
    if (buttonLState != stableButtonLState) {
      stableButtonLState = buttonLState;

      // Com INPUT_PULLUP, pressionado = LOW
      if (stableButtonLState == LOW) {
        clicked = true;
      }
    }
  }

  lastButtonLState = buttonLState;

  return clicked;
}

void moveRight() {
  // Botão direito aumenta: L1 -> L2 -> L3 ...
  // Se já estiver no L9 e o jogador da direita clicar, ganha
  if (currentLed == 8) {
    winner = -1;
    startEndEffect();
  } else {
    currentLed++;
    showCurrentLed();
  }
}

void moveLeft() {
  // Botão esquerdo diminui: L9 -> L8 -> L7 ...
  // Se já estiver no L1 e o jogador da esquerda clicar, ganha
  if (currentLed == 0) {
    winner = 1;
    startEndEffect();
  } else {
    currentLed--;
    showCurrentLed();
  }
}

void showCurrentLed() {
  turnAllLedsOff();
  digitalWrite(ledPins[currentLed], HIGH);
}

void turnAllLedsOn() {
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(ledPins[i], HIGH);
  }
}

void turnAllLedsOff() {
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(ledPins[i], LOW);
  }
}

void runStartEffect() {
  if (millis() - effectPreviousTime >= startEffectInterval) {
    effectPreviousTime = millis();
    effectStep++;

    if (effectStep % 2 == 0) {
      turnAllLedsOn();
    } else {
      turnAllLedsOff();
    }

    // 6 passos = acende/apaga 3 vezes
    if (effectStep >= 6) {
      doingStartEffect = false;

      currentLed = 4; // L5
      showCurrentLed();

      resetButtons();
    }
  }
}

void startEndEffect() {
  doingEndEffect = true;
  gameEnded = true;

  effectStep = 0;
  effectPreviousTime = millis();

  turnAllLedsOff();
}

void runEndEffect() {
  if (millis() - effectPreviousTime >= endEffectInterval) {
    effectPreviousTime = millis();

    turnAllLedsOff();

    int sequenceIndex = effectStep % 7;

    if (winner == -1) {
      digitalWrite(ledPins[rightWinSequence[sequenceIndex]], HIGH);
    }

    if (winner == 1) {
      digitalWrite(ledPins[leftWinSequence[sequenceIndex]], HIGH);
    }

    effectStep++;

    // 7 LEDs na sequência x 3 repetições = 21 passos
    if (effectStep >= 21) {
      doingEndEffect = false;
      turnAllLedsOff();
    }
  }
}

void resetButtons() {
  buttonRState = digitalRead(buttonRPin);
  lastButtonRState = buttonRState;
  stableButtonRState = buttonRState;
  lastDebounceRTime = millis();

  buttonLState = digitalRead(buttonLPin);
  lastButtonLState = buttonLState;
  stableButtonLState = buttonLState;
  lastDebounceLTime = millis();
}