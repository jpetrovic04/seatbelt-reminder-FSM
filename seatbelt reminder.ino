const int motorPin=38;
const int beltPin=39;
const int alarmPin=5;

const unsigned long beltDelay = 5000;
const unsigned long beepInterval = 200;

enum FsmStateType{OFF,WAIT,CHECK,OKK,ALARM};
FsmStateType fsmState=OFF;

unsigned long stateStartTime = 0;
unsigned long lastBeepTime = 0;
unsigned long currentTime=0;
bool alarmState = false;
int motorState=0;
int beltState=0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(motorPin,INPUT_PULLDOWN);
  pinMode(beltPin,INPUT_PULLDOWN);
  pinMode(alarmPin, OUTPUT);
  digitalWrite(alarmPin, HIGH);
}

void loop() {
  // put your main code here, to run repeatedly:
  currentTime=millis();
  motorState=digitalRead(motorPin);
  beltState=digitalRead(beltPin);

  switch(fsmState)
  {
    case OFF:
      alarmState=false;
      if(motorState==HIGH)
      {
        fsmState=WAIT;
        stateStartTime = currentTime;
      }
    break;

    case WAIT:
      if(motorState==LOW) fsmState=OFF;
      else if (currentTime - stateStartTime >= beltDelay) 
      {
        fsmState = CHECK;
      }
    break;

    case CHECK:
      if (motorState == LOW) 
      {
        fsmState = OFF;
      } 
      else if (beltState == HIGH) 
      {
        fsmState = OKK;
      } 
      else 
      {
        fsmState = ALARM;
        lastBeepTime = currentTime;
      }
    break;

    case ALARM:
      if (motorState == LOW)
      {
        fsmState = OFF;
      } 
      else if (beltState == HIGH) 
      {
        fsmState = OKK;
        alarmState = false;
      } 
      else 
      {
        if (currentTime - lastBeepTime >= beepInterval) 
        {
          alarmState = !alarmState;
          lastBeepTime = currentTime;
        }
      }
      break;

    case OKK:
      alarmState = false;
      if (motorState == LOW)
      {
        fsmState = OFF;
      } 
      else if (beltState == LOW) 
      {
        fsmState = ALARM;
        lastBeepTime = currentTime;
      }
    break;
  }
  digitalWrite(alarmPin,!alarmState);
   Serial.print("Trenutno stanje: ");

  switch(fsmState) {
    case OFF: Serial.println("OFF"); break;
    case WAIT: Serial.println("WAIT"); break;
    case CHECK: Serial.println("CHECK"); break;
    case OKK: Serial.println("OKK"); break;
    case ALARM: Serial.println("ALARM"); break;
    default: Serial.println("NEPOZNATO STANJE"); break; 
  }
  delay(50);
}
