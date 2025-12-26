
#ifndef GLOBAL_H
#define GLOBAL_H


//Global
//------------------------------------------
//timer
uint16_t  Every1sCounter;
//bool      Every1s;

#define   IDLE_TIME  120   //seconds
uint16_t  idleTime = IDLE_TIME;


enum {NONE, TAP, GLASS, BOTTLE05, BOTTLE10, BOTTLE15} enum_mode;   //BIGGLASS
uint8_t   mode        = TAP;
uint8_t   tot_mods    = 5;
uint16_t  flow        = 0;

bool      b_display   = false;
bool      dispensing  = false;
bool      firstCup    = true;
bool      updating    = false;
bool      newGlass    = false;
bool      operating   = false;     
bool      done        = false;
bool      resetIcon   = false;

#define MIN_CUP      49
#define MAX_CUP      53
// #define MIN_CUP      1
// #define MAX_CUP      4
int8_t  cupNumbers = MIN_CUP;


extern void interruptTimer();
extern void countFlow();
extern void resetOperations();

//cwater level count
#define FULL_TAP        4150
#define FULL_GLASS      520
#define FULL_BIGGLASS   800
#define FULL_BOTTLE05   1040
#define FULL_BOTTLE10   1945
#define FULL_BOTTLE15   3120
uint16_t maxFull[] = {0, FULL_TAP, FULL_GLASS, FULL_BIGGLASS, FULL_BOTTLE05, FULL_BOTTLE10, FULL_BOTTLE15};


//NTC
//------------------------------------------
#define NTC_VALUES   31
uint16_t ntcTable[NTC_VALUES][2] = {
{0 ,  238},
{1 ,  248},
{2 ,  257},
{3 ,  267},
{4 ,  277},
{5 ,  288},
{6 ,  298},
{7 ,  309},
{8 ,  319},
{9 ,  330},
{10,  341},
{11,  352},
{12,  363},
{13,  375},
{14,  386},
{15,  397},
{16,  409},
{17,  420},
{18,  432},
{19,  443},
{20,  455},
{21,  466},
{22,  478},
{23,  489},
{24,  500},
{25,  511},
{26,  523},
{27,  534},
{28,  545},
{29,  556},
{30,  567},
};

#define NTC_VALUES   7
uint8_t  keysSamples    = NTC_VALUES; 
uint16_t keysTable[] = {368, 409, 450, 511, 593, 696, 839};
enum {NN ,C ,B ,BC ,A ,ABC ,AB} enum_keys;  
uint16_t keysSum          = 0;
uint8_t  keyPressed       = 0;


#define  MAX_SAMPLES      5
uint8_t  analogSamples    = MAX_SAMPLES;   //array to store the samples
uint16_t ntcSum           = 0;
uint16_t ntcValue         = 0;

#define  MAX_SECRESET     5
uint8_t  secReset         = MAX_SECRESET;   //array to store the samples


//Display
//------------------------------------------
#define SCREEN_H 128 // OLED display width, in pixels
#define SCREEN_W 32 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// The pins for I2C are defined by the Wire-library. 
// On an arduino UNO:       A4(SDA), A5(SCL)
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32

#define delayAnimation  5
#define delta_x         7
#define delta_y         3

 typedef struct 
 {
  int16_t x;
  int16_t y;
  uint16_t w;
  uint16_t h;
  const uint8_t PROGMEM  *bmp;
}icon_t;

extern icon_t arrayIconFull[];
extern icon_t arrayIconEmpty[];
extern icon_t arrayIconNumber[];

#define icon_one_X    9
#define icon_one_Y    59
#define icon_one_W    16
#define icon_one_H    15

#define icon_two_X    9
#define icon_two_Y    59
#define icon_two_W    16
#define icon_two_H    15

#define icon_three_X    9
#define icon_three_Y    59
#define icon_three_W    16
#define icon_three_H    15

#define icon_four_X    9
#define icon_four_Y    59
#define icon_four_W    16
#define icon_four_H    15

#define error_X    1
#define error_Y    43
#define error_W    32
#define error_H    44

#define drop_empty_X    1
#define drop_empty_Y    43
#define drop_empty_W    32
#define drop_empty_H    44

#define drop_full_X   1
#define drop_full_Y   43
#define drop_full_W   32
#define drop_full_H   44

#define glass_empty_X    1
#define glass_empty_Y    48
#define glass_empty_W    32
#define glass_empty_H    39

#define glass_full_X    1
#define glass_full_Y    48
#define glass_full_W    32
#define glass_full_H    39

#define bigGlass_empty_X    1
#define bigGlass_empty_Y    42
#define bigGlass_empty_W    32
#define bigGlass_empty_H    48

#define bigGlass_full_X    1
#define bigGlass_full_Y    42
#define bigGlass_full_W    32
#define bigGlass_full_H    48

#define bottle05_empty_X    1
#define bottle05_empty_Y    18
#define bottle05_empty_W    32
#define bottle05_empty_H    93

#define bottle05_full_X    1
#define bottle05_full_Y    18
#define bottle05_full_W    32
#define bottle05_full_H    93

#define bottle10_empty_X    1
#define bottle10_empty_Y    18
#define bottle10_empty_W    32
#define bottle10_empty_H    93

#define bottle10_full_X    1
#define bottle10_full_Y    18
#define bottle10_full_W    32
#define bottle10_full_H    93

#define bottle15_empty_X    1
#define bottle15_empty_Y    18
#define bottle15_empty_W    32
#define bottle15_empty_H    93

#define bottle15_full_X    1
#define bottle15_full_Y    18
#define bottle15_full_W    32
#define bottle15_full_H    93

void scrollLeft(uint8_t mode);
void scrollRight(uint8_t mode);
void fillnewGlass(icon_t icon, uint8_t percent);
void drawIcon(icon_t icon);



//Inputs
//------------------------------------------
#define INPUT_BUTTON_UP       9 //8
#define INPUT_BUTTON_DOWN     8 //9
#define INPUT_BUTTON_LEFT     10  //11
#define INPUT_BUTTON_RIGHT    11  //10
#define OUTPUT_VALVE_LED      13
#define OUTPUT_VALVE          7
#define INPUT_FLOW_SENSOR     2
#define OUTPUT_FLOW_GND       3
#define OUTPUT_FLOW_5V        4
#define INPUT_NTC             A0
#define INPUT_KEYS            A1

#define  b_UP       1
#define  b_DOWN     2
#define  b_LEFT     3
#define  b_RIGHT    4


void buttons(void);
void inputsManager(void);



//Keyboard
//------------------------------------------
extern uint8_t  inputKeysRegister, oldKeysRegister, xorKeysRegister, keysRegister, keysRegisterPressed, keysRegisterReleased, keysRegisterLongPress, oldMainKeysRegister;
extern uint8_t  counterDebounce, counterLongPress, longPressCounter;
extern uint8_t  max_debounce;
extern uint8_t  max_long;


#endif
