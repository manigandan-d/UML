#define LED_PIN 9 

const uint8_t PWM_OFF = 0; 
const uint8_t PWM_DIM = 64; 
const uint8_t PWM_MEDIUM = 153; 
const uint8_t PWM_BRIGHT = 255; 

enum State {
  STATE_OFF, 
  STATE_DIM, 
  STATE_MEDIUM, 
  STATE_BRIGHT
};

State currState = STATE_OFF;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("Moore LED control ready. Type 'ON' or 'OFF'.");
  enterState(STATE_OFF);
}

void loop() {
  if(Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if(cmd.equalsIgnoreCase("ON")) {
      processEvent_ON();
    }

    else if(cmd.equalsIgnoreCase("OFF")) {
      processEvent_OFF();
    }

    else {
      Serial.println("Invalid command. Type 'ON' or 'OFF'.");
    }
  }
}

void processEvent_ON() {
  Serial.println("Event: ON");

  switch(currState) {
    case STATE_OFF: 
      enterState(STATE_DIM);
      break; 

    case STATE_DIM:
      enterState(STATE_MEDIUM);
      break; 

    case STATE_MEDIUM: 
      enterState(STATE_BRIGHT);
      break; 

    case STATE_BRIGHT:
      enterState(STATE_DIM);
      break; 
  }
}

void processEvent_OFF() {
  Serial.println("Event: OFF");

  switch(currState) {
    case STATE_OFF: 
      Serial.println("Already OFF");
      break; 

    case STATE_DIM:
    case STATE_MEDIUM: 
    case STATE_BRIGHT:
      enterState(STATE_OFF);
      break; 
  }
}

void enterState(State newState) {
  currState = newState;

  switch(newState) {
    case STATE_OFF: 
      analogWrite(LED_PIN, PWM_OFF);
      Serial.println("State: OFF -> Light Off");
      break; 

    case STATE_DIM: 
      analogWrite(LED_PIN, PWM_DIM);
      Serial.println("State: DIM -> Light Dim");
      break; 

    case STATE_MEDIUM: 
      analogWrite(LED_PIN, PWM_MEDIUM);
      Serial.println("State: MEDIUM -> Medium Brightness");
      break; 

    case STATE_BRIGHT: 
      analogWrite(LED_PIN, PWM_BRIGHT);
      Serial.println("State: BRIGHT -> Full Brightness");
      break; 
  }
}
