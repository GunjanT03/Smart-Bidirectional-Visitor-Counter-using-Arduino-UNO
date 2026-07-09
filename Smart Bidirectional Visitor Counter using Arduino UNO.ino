#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pins
int ir1 = 10;   // Entry sensor
int ir2 = 11;   // Exit sensor
int relay = 4;

// Variables
int count = 0;

// State machine states
int state = 0;

unsigned long timerStart = 0;
bool timerActive = false;

void setup()
{
  pinMode(ir1, INPUT);
  pinMode(ir2, INPUT);
  pinMode(relay, OUTPUT);

  digitalWrite(relay, HIGH); // Relay OFF initially

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Classroom");
  delay(2000);
  lcd.clear();
}

void loop()
{
  int s1 = digitalRead(ir1);
  int s2 = digitalRead(ir2);

  switch(state)
  {
    case 0: // Idle
      if(s1 == LOW) state = 1;   // Possible ENTRY
      else if(s2 == LOW) state = 2; // Possible EXIT
      break;

    case 1: // IR1 triggered (ENTRY step 1)
      if(s2 == LOW)
      {
        count++;          // ENTRY confirmed
        digitalWrite(relay, LOW); // Turn ON
        timerActive = false;
        state = 3;
      }
      break;

    case 2: // IR2 triggered (EXIT step 1)
      if(s1 == LOW)
      {
        if(count > 0) count--;  // EXIT confirmed

        if(count == 0)
        {
          timerStart = millis();
          timerActive = true;
        }
        state = 3;
      }
      break;

    case 3: // Wait until both sensors are free
      if(s1 == HIGH && s2 == HIGH)
      {
        state = 0; // Ready for next person
      }
      break;
  }

  // Relay OFF after 10 seconds if empty
  if(timerActive && count == 0)
  {
    if(millis() - timerStart >= 10000)
    {
      digitalWrite(relay, HIGH); // OFF
      timerActive = false;
    }
  }

  // LCD Display
  lcd.setCursor(0, 0);
  lcd.print("Students: ");
  lcd.print(count);
  lcd.print("   ");

  lcd.setCursor(0, 1);

  if(digitalRead(relay) == LOW)
  {
    lcd.print("Power: ON ");
  }
  else
  {
    lcd.print("Power: OFF");
  }

  delay(50);
}