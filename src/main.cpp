#include <Arduino.h>

#define BTN_UP     38
#define BTN_DOWN   41
#define BTN_LEFT   39
#define BTN_RIGHT  40

struct ButtonStates {
  bool up;
  bool down;
  bool left;
  bool right;
};

// Shared button state
volatile ButtonStates buttons = {false, false, false, false};

// Print JSON
void printJSON(const ButtonStates &b) {
  Serial.print("{\"up\":");    Serial.print(b.up ? "true" : "false");
  Serial.print(",\"down\":");  Serial.print(b.down ? "true" : "false");
  Serial.print(",\"left\":");  Serial.print(b.left ? "true" : "false");
  Serial.print(",\"right\":"); Serial.print(b.right ? "true" : "false");
  Serial.println("}");
}

void buttonsTask(void *parameter) {
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);

  for (;;) {
    // Update shared state
    buttons.up    = (digitalRead(BTN_UP) == LOW);
    buttons.down  = (digitalRead(BTN_DOWN) == LOW);
    buttons.left  = (digitalRead(BTN_LEFT) == LOW);
    buttons.right = (digitalRead(BTN_RIGHT) == LOW);

    vTaskDelay(50 / portTICK_PERIOD_MS); // debounce + yield
  }
}

void setup() {
  Serial.begin(115200);
  xTaskCreate(buttonsTask, "Buttons Task", 2048, NULL, 1, NULL);
}

void loop() {
  // Copy volatile struct member-by-member to local variable
  ButtonStates currentButtons;
  noInterrupts(); // optional: ensure a consistent snapshot
  currentButtons.up    = buttons.up;
  currentButtons.down  = buttons.down;
  currentButtons.left  = buttons.left;
  currentButtons.right = buttons.right;
  interrupts();

  // Print JSON only if any button is pressed
  if (currentButtons.up || currentButtons.down || currentButtons.left || currentButtons.right) {
    printJSON(currentButtons);
   
    vTaskDelay(100 / portTICK_PERIOD_MS); // debounce + yield
  }
}