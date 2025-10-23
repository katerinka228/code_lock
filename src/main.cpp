#include <Arduino.h>

#define BUTTON_1 19
#define BUTTON_2 18
#define BUTTON_3 5
#define BUTTON_4 17
#define RELAY 14
#define LAMP 25
#define PHOTORESISTOR 26

int code[] = {1, 3, 3, 1, 4, 2};
int buffer[6];
int currPos = 0;

void resetInput() { 
  currPos = 0; 
}

void inputDigit(int numb) {
  buffer[currPos++] = numb;
  if (currPos == 6) {
    bool ok = true;
    for (int i = 0; i < 6; i++)
    {
      if (buffer[i] != code[i]) 
      ok = false; 
    } 
    if (ok) {
      Serial.println("OK");
      digitalWrite(RELAY, HIGH);
      for (int i = 0; i < 20; i++) // 10 сек мигает лампочка
      {
        digitalWrite(LAMP, !digitalRead(LAMP)); 
        delay(500);
      }
      digitalWrite(RELAY, LOW);
    } else {
      Serial.println("Retry input");
      delay(1000);
    }
    resetInput();
  }
}

int readButtons() {
  if (digitalRead(BUTTON_1) == LOW)
  {
    Serial.println("1");
    return 1;
  } 
  if (digitalRead(BUTTON_2) == LOW)
  {
    Serial.println("2");
    return 2;
  } 
  if (digitalRead(BUTTON_3) == LOW)
  {
    Serial.println("3");
    return 3;     
  } 
  if (digitalRead(BUTTON_4) == LOW)
  {
    Serial.println("4");
    return 4;   
  } 
  return 0;
}

bool isNightAnalog() {
  static bool night = false;
  int v = analogRead(PHOTORESISTOR);
  if (v >= 1500){
    return true;
  }
  else{
    return false;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_1, INPUT_PULLUP);
  pinMode(BUTTON_2, INPUT_PULLUP);
  pinMode(BUTTON_3, INPUT_PULLUP);
  pinMode(BUTTON_4, INPUT_PULLUP);
  pinMode(RELAY, OUTPUT);
  pinMode(LAMP, OUTPUT);

  digitalWrite(LAMP, LOW);
  delay(2000);
  digitalWrite(RELAY, LOW);
  analogReadResolution(12);
}

void loop() {
  bool night = isNightAnalog();
  delay(10);

  if (night) 
  {
    digitalWrite(RELAY, LOW);
    digitalWrite(LAMP, HIGH);
    int inputCode = readButtons();
    if (inputCode) {
      inputDigit(inputCode);
      delay(200); 
    }
    else { delay(10); }
  } 
  else // день
  {
    digitalWrite(LAMP, LOW);
    digitalWrite(RELAY, HIGH);
    resetInput();
  }
}