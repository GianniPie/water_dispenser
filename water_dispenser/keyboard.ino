
#ifndef GLOBAL_H
#include "declarations.h"
#endif

uint8_t  inputKeysRegister, oldKeysRegister, xorKeysRegister, keysRegister, keysRegisterPressed, keysRegisterReleased, keysRegisterLongPress, oldMainKeysRegister = 0;
uint8_t  counterDebounce, counterLongPress, longPressCounter = 0;
uint8_t  max_debounce  = 5;
uint8_t  max_long = 50;


void buttons(void)
{

  if(bitRead(keysRegisterPressed, b_LEFT))
  {
    if(mode > 1)
      mode--;
    else
      mode = tot_mods;
    
    resetOperations();
    scrollLeft(mode);
  }


  if(bitRead(keysRegisterPressed, b_RIGHT))
  {
    if(mode < tot_mods)
      mode++;
    else
      mode = 1;

    resetOperations();  
    scrollRight(mode);
  }


  if(bitRead(keysRegisterPressed, b_UP))
  {
    resetOperations();
    updating = true;
    drawIcon(arrayIconEmpty[mode]);
  }


  if(bitRead(keysRegisterPressed, b_DOWN))
  {
    if(mode == TAP)
    {
      drawIcon(drop_full);
    }
    else
    {
      if(mode == GLASS)
      {
        if(!firstCup)
        {
          if(cupNumbers < MAX_CUP)
            cupNumbers++;
          else
            cupNumbers = MIN_CUP;
        }

        firstCup = false;
        pageElements(mode);
        drawIcon(arrayIconEmpty[mode]);
      }

      if(!dispensing)
        drawIcon(arrayIconEmpty[mode]);
    }
    dispensing = true;
  }
  
  if(bitRead(keysRegisterReleased, b_DOWN))
  {
    if(mode == TAP) 
    {
      dispensing = false;
      drawIcon(drop_empty);
    }
  }
   
    
}


void inputsManager(void)
{

      #ifdef AN_KEYS 
      keysSum = analogRead(INPUT_KEYS); 

      uint8_t k;
      for(k = 0; k < NTC_VALUES; k++)
      {
        if(keysSum > keysTable[k] -15 && keysSum < keysTable[k] +15)
          break;
      }

      Serial.println(k);
      keyPressed = k; 
      keysSum = 0;
      #endif

  inputKeysRegister = 0b00000000;
  bitWrite(inputKeysRegister, b_UP, !digitalRead(INPUT_BUTTON_UP));
  bitWrite(inputKeysRegister, b_DOWN, !digitalRead(INPUT_BUTTON_DOWN));
  bitWrite(inputKeysRegister, b_LEFT, !digitalRead(INPUT_BUTTON_LEFT));
  bitWrite(inputKeysRegister, b_RIGHT, !digitalRead(INPUT_BUTTON_RIGHT));

      #ifdef AN_KEYS
      if(keyPressed == 1)
        bitSet(inputKeysRegister, b_RIGHT);

      if(keyPressed == 2)
        bitSet(inputKeysRegister, b_DOWN);

      if(keyPressed == 4)
        bitSet(inputKeysRegister, b_LEFT);
      #endif

  //^ = exor
  xorKeysRegister = inputKeysRegister ^ oldKeysRegister;   // 1 = variazione 
  oldKeysRegister = inputKeysRegister;

  if(xorKeysRegister)
  { // variato lo stato di un tasto
    counterDebounce = 0;
    idleTime = IDLE_TIME;
    operating = true;
  }
  else
  { // lo stato dell'input non è variato   
    if(counterDebounce < max_debounce) 
    {
      counterDebounce++;
    }
    else
    {
      keysRegister = oldKeysRegister;
      counterDebounce = max_debounce;       
    }
  }    

  if(millis() - longPressCounter > 10)
  {
    longPressCounter = millis();
    
    if(keysRegister) { // lo stato dell'input non è variato   
      if(counterLongPress < max_long) 
      {
        counterLongPress++;
      }
      else
      {
        keysRegisterLongPress = keysRegister;     
      }
    }  
  }
      
  if(keysRegisterReleased)
  {
    keysRegisterLongPress = 0;
    counterLongPress = 0;
  }

  keysRegisterPressed = keysRegister & (~(oldMainKeysRegister));
  keysRegisterReleased= (~(keysRegister)) & oldMainKeysRegister;
  oldMainKeysRegister = keysRegister;

}
