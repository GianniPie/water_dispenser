

#include <Adafruit_SSD1306.h>
#include "Adafruit_GFX.h"
#include <TimerOne.h>


#ifndef GLOBAL_H
#include "declarations.h"
#endif

//Comment this for final relise
//#define AN_KEYS
//#define SIMULATION

Adafruit_SSD1306 display(SCREEN_H, SCREEN_W, &Wire, OLED_RESET);



void setup() {
  Serial.begin(9600);

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  Serial.println("Serial ready");

  display.setRotation(3); //2=90 degrees. 3=180 degrees
  display.invertDisplay(false);
  display.dim(true);
  display.clearDisplay();

  Timer1.initialize(100000);  
  Timer1.attachInterrupt(interruptTimer);

  pinMode(OUTPUT_VALVE, OUTPUT);
  pinMode(OUTPUT_VALVE_LED, OUTPUT);
  pinMode(INPUT_FLOW_SENSOR, INPUT);
  pinMode(OUTPUT_FLOW_GND, OUTPUT);
  pinMode(OUTPUT_FLOW_5V, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(INPUT_FLOW_SENSOR), countFlow, FALLING); //LOW CHANGE RISING FALLING

  pinMode(INPUT_BUTTON_UP,    INPUT_PULLUP);
  pinMode(INPUT_BUTTON_DOWN,  INPUT_PULLUP);
  pinMode(INPUT_BUTTON_LEFT,  INPUT_PULLUP);
  pinMode(INPUT_BUTTON_RIGHT, INPUT_PULLUP);

  pinMode(INPUT_NTC, INPUT);
  pinMode(INPUT_KEYS, INPUT);

  digitalWrite(OUTPUT_FLOW_GND, LOW);
  digitalWrite(OUTPUT_FLOW_5V, HIGH);
  
  mode = TAP;
  display.clearDisplay();
  scrollLeft(mode);
  operating = true;
}



void loop() {

  inputsManager();
  buttons();

  if(resetIcon)
  {
    resetIcon = false;
    drawIcon(arrayIconEmpty[mode]);
    pageElements(mode);
    display.display();
  }

  if(dispensing || updating) 
  {
    #ifdef SIMULATION
    countFlow();
    #endif

    if(b_display)
    {      
      b_display = false;
      updating = false;

      uint32_t percent = 100 * (uint32_t)flow / maxFull[mode];
      pageElements(mode);
      fillPercent(mode, percent);
      //Serial.println((String)flow + "  " + percent);
    }
  }

  if(!operating)
  {
    //idle
    operating = true;
    mode = TAP;
    display.dim(true);
    resetOperations();
    display.clearDisplay();
    drawIcon(arrayIconEmpty[mode]);
    pageElements(mode);
    display.display();
    //Serial.println("idle");
  }

  digitalWrite(OUTPUT_VALVE, dispensing);
  digitalWrite(OUTPUT_VALVE_LED, dispensing);
}



void resetOperations() {
  flow = 0;
  dispensing = false;
  cupNumbers = MIN_CUP;
  firstCup = true;
  done = false;
  resetIcon = false;
  secReset = MAX_SECRESET;
  newGlass = false;
  display.dim(false);
}



void countFlow() {

  if(dispensing)
  {
    switch (mode)
    {
      case BOTTLE05:
      case BOTTLE10:
      case BOTTLE15:
        if(flow > maxFull[mode])
        {
          flow = 0;
          dispensing = false;
          done = true;
        }
        else
          flow++;
        break;

      case GLASS:
        if(cupNumbers >= MIN_CUP)
        {
          if(flow >= maxFull[mode])
          {
            flow = 0;
            newGlass = true;
            cupNumbers--;
          }
          else
            flow++;
        }
        else
        {
          cupNumbers = MIN_CUP;
          dispensing = false;
          done = true;
        }
        break;

      case TAP:
      break;
    }
  }
}



void interruptTimer() {
  //**************************************************************************
  //Code here for events every 100ms
  b_display = 1;

  //**************************************************************************
  if (Every1sCounter == 10) { Every1sCounter = 0; //Every1s = 1;
    //Code here for events every 1s

    if(idleTime)
      idleTime--;
    else
    {
      idleTime = IDLE_TIME;
      operating = false;
    }
    
    if(done)
    {
      if(secReset)
        secReset--;
      else
      {
        done = false;
        secReset = MAX_SECRESET;
        resetIcon = true;
      }
    }

    if(analogSamples)
    {
      analogSamples--;
      ntcSum += analogRead(INPUT_NTC);
    }
    else
    {
      analogSamples = MAX_SAMPLES;

      // Calculate NTC resistance
      ntcSum = ntcSum / MAX_SAMPLES;

      uint8_t i;
      for(i = 0; i < NTC_VALUES; i++)
      {
        if(ntcSum < ntcTable[i][1])
          break;
      }
      ntcValue = ntcTable[i][0];
      ntcSum = 0;
    }

  //**************************************************************************
  }  Every1sCounter++;
}
