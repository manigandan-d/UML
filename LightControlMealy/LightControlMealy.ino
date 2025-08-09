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
  analogWrite(LED_PIN, PWM_OFF);
  Serial.begin(115200);
  Serial.println("Mealy LED control ready. Type 'ON' or 'OFF'.");
  printState();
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
      doAction(PWM_DIM);
      transitionTo(STATE_DIM);
      break; 

    case STATE_DIM:
      doAction(PWM_MEDIUM);
      transitionTo(STATE_MEDIUM);
      break; 

    case STATE_MEDIUM:
      doAction(PWM_BRIGHT);
      transitionTo(STATE_BRIGHT);
      break; 

    case STATE_BRIGHT:
      doAction(PWM_DIM);
      transitionTo(STATE_DIM);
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
      doAction(PWM_OFF);
      transitionTo(STATE_OFF);
      break; 
  }
}

void doAction(uint8_t pwmValue) {
  analogWrite(LED_PIN, pwmValue);
  Serial.print("Set PWM = ");
  Serial.println(pwmValue);
}

void transitionTo(State next) {
  Serial.print("Transition: ");
  printStateName(currState);
  Serial.print(" -> ");
  printStateName(next);
  Serial.println();
  currState = next;
  printState(); 
}

void printStateName(State s) {
  switch(s) {
    case STATE_OFF: 
      Serial.print("Off");
      break; 

    case STATE_DIM: 
      Serial.print("Dim");
      break; 

    case STATE_MEDIUM: 
      Serial.print("Medium");
      break; 

    case STATE_BRIGHT: 
      Serial.print("Bright");
      break; 
  }
}

void printState() {
  Serial.print("Current State: ");
  printStateName(currState);
  Serial.println();
}
