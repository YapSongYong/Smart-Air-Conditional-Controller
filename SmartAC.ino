#include <Wire.h>
#include "RichShieldNTC.h"
#include "RichShieldPassiveBuzzer.h"
#include "RichShieldTM1637.h"

// Pin definitions
#define NTC_PIN A1
#define PassiveBuzzerPin 3
#define LED_RED 4
#define LED_GREEN 5
#define LED_BLUE 6
#define BUTTONK1 8
#define BUTTONK2 9
#define CLK 10
#define DIO 11

//Define BUZZER tone
#define NOTE_L1 262
#define NOTE_M1 523
#define NOTE_H1 1046
#define NOTE_H5 1568
#define NOTE_H6 1760
#define NOTE_H7 1976


// Component objects
NTC temper(NTC_PIN);
PassiveBuzzer buz(PassiveBuzzerPin);
TM1637 disp(CLK, DIO);

// Variables
bool airconState = false; // false = off & true = on
int k1Previous = HIGH; // Default HIGH for INPUT_PULLUP
//k1Current => to be used locally for upcoming fuctions/

// void declarations
int displayTemperature();
void updateDisplay();
int selectTemperature();
void temperatureRoutine();
int Timerfan();
void timerdown(int timer);

void setup()
{
  pinMode(PassiveBuzzerPin, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUTTONK1, INPUT_PULLUP);
  pinMode(BUTTONK2, INPUT_PULLUP);

  Serial.begin(9600);

  disp.init();
  disp.set(5); // Set brightness level (0–7)
}

void loop()
{
 //Make a constant detection of the falling edge of k1 before & after selectTemperature
 //This loop is basically made for a toggle of state "ON" & "OFF"
 //"ON" Starts the aircon & fan system and runs the routine
 //"OFF" Stops and reset the aircon & fan system

 int k1current;
 k1current = digitalRead(BUTTONK1);
  if(k1Previous == HIGH && k1current == LOW)
  {
    delay(50); // Debounce time
    if(k1current == LOW)
    {
      if(!airconState) // acts as a toggle to flip 
      {
          airconState = true;
          temperatureRoutine(); // runs temperatureRoutine after airconState becomes true
      }
        else
      {
          airconState = false; // acts upon when button is clicked
      }
    }
  }
k1Previous = k1current; // updates the button to be at HIGH once again 

updateDisplay();
}

void temperatureRoutine() /* Assigned the values of the selected temperature to SELECTED and assinged the displayed temperature to actltemp.
Checks if the the actual temperature = the user desired temperature if yes runs the timer 
, if no serial prints "The temperature is not Reached yet."
*/
{ 
  // 1st runs temperature selection
  int SELECTED = selectTemperature(); /*If the current temp is equal to the actual temperature , fan turns off*/
  int actltemp = displayTemperature();
  
  if(actltemp == SELECTED){
  // 2nd Show selected temperature
  disp.display(SELECTED);
  delay(2000); // Shows the desired temp for 2s
  buz.playTone(NOTE_H7, 500);
  }
  else if (actltemp > SELECTED){  /*If the current temp is higher, User is promted to selected a timer for the fan */
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_BLUE, HIGH);
    delay(1000);
    buz.playTone(NOTE_H5, 500);
    int timer = Timerfan();
    timerdown(timer);
  }
  else if (actltemp < SELECTED){  /*If the current temp is lower, fan turns off*/
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_BLUE, HIGH);
    delay(1000);
    buz.playTone(NOTE_H6, 500);
  }
}
int selectTemperature(){   
   /* User sets desired temperature by clicking K2 to go through the temperature from 20 to 30 
   , desired temperature is choosen by clicking K1 and temperature is returned  */

  int temp = 20;
  int lastK2 = HIGH, lastK1 = HIGH;

  digitalWrite(LED_BLUE, HIGH);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, LOW);
  buz.playTone(NOTE_H1, 300);
  Serial.println("Select the temperature ");
  disp.display(temp);

    while(true){
      int curK2 = digitalRead(BUTTONK2);
        if(lastK2 == HIGH &&  curK2 == LOW){
          delay(60);
        if (digitalRead(BUTTONK2) == LOW){
         if (temp < 30 ){
            temp++;
            disp.display(temp);
         }
         else{
          temp = 19;
         }
         }
      }
  lastK2 = curK2;

  int curK1 = digitalRead(BUTTONK1);
  if (lastK1 == HIGH && curK1 == LOW){
    delay(60);
    if (digitalRead(BUTTONK1) == LOW){
      while(digitalRead(BUTTONK1) == LOW);
      return temp;
    }
  }
 }
}
int displayTemperature() //displays the actual temperature of the room and returns the value of the temperature/
{
  int temperature = temper.getTemperature();
  int8_t buf[4];
  if (temperature < 0) {
    buf[0] = INDEX_NEGATIVE_SIGN;
    temperature = -temperature;
  } else if (temperature < 100) {
    buf[0] = INDEX_BLANK;
  } else {
    buf[0] = temperature / 100;
  }
  temperature %= 100;
  buf[1] = temperature / 10;
  buf[2] = temperature % 10;
  buf[3] = 12;  // Celsius symbol

  disp.display(buf);
  return temperature;
}

int Timerfan() {   //User clicks button K2 to go through the array of timer , User clickes button K1 to select the time/
  int scroller = 0;
  int timer[] = {10, 20, 30, 40};
  int lastK2 = HIGH, lastK1 = HIGH;

  digitalWrite(LED_BLUE, HIGH);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, LOW);
  
  buz.playTone(NOTE_H1, 300);
  Serial.println("Set the timer ");
  disp.display(timer[scroller]);

  while (true) {
    int curK2 = digitalRead(BUTTONK2);
    if (lastK2 == HIGH && curK2 == LOW) {
      delay(60);
      if (digitalRead(BUTTONK2) == LOW) {
        if (scroller < 3) {
          scroller++;
        } else {
          scroller = 0;
        }
        disp.display(timer[scroller]);
      }
    }
    lastK2 = curK2;

    int curK1 = digitalRead(BUTTONK1);
    if (lastK1 == HIGH && curK1 == LOW) {
      delay(60);
      if (digitalRead(BUTTONK1) == LOW) {
        while (digitalRead(BUTTONK1) == LOW);
        return timer[scroller];  // correct value now returned
      }
    }
    lastK1 = curK1;
  }
}

void timerdown(int timer){        
  /*Timer runs for however long the user sets it , the timer goes down each second and is displayed 
  , a buzzer is sound after the timer ends done*/
  while (timer > 0) {
    disp.display(timer);
    timer--;
    delay(1000);
  }
 buz.playTone(NOTE_H1, 300);
}

void updateDisplay()
{
  if(airconState) // when high
  {
    digitalWrite(LED_BLUE, HIGH); // BLUE LED LIGHTS UP
    digitalWrite(LED_GREEN, LOW); // GREEN LED LIGHTS OFF
    digitalWrite(LED_RED, LOW); // RED LED REMAINS OFF
    uint8_t onState[4]  = {18,1,6,18}; // display"H16H"
    for(int i = 0; i < 4; i++) // runs the array to display all of the element at once
    {
      disp.display(i, onState[i]);
    }
  }
  else // when low
  {
    digitalWrite(LED_BLUE, LOW); // BLUE LED REMAINS OFF
    digitalWrite(LED_GREEN, LOW); // GREEN LED REMAINS OFF
    digitalWrite(LED_RED, HIGH); // RED LED LIGHTS UP
    uint8_t offState[4]  = {17,0,15,15}; // display "0FF"
    for(int i = 0; i < 4; i++) // runs the array to display all of the element at once
    {
      disp.display(i, offState[i]);
    }
  }
}