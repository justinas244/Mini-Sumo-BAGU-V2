/**
 * Example 02: Sensor Bitmask Reading
 * Demonstrates how to read sensors as bitmasks
 * 
 * This example shows efficient sensor reading using
 * bitmask operations for faster and more compact code.
 */

#include <Vexor.h>
#include <IRremote.h>
#include <EEPROM.h>


Vexor robot;  // Create robot object

//SENSORS SUMS
byte line_sum = 0;
byte sharp_sum = 0;


//robot.robot.robot.motor CONTROL VARIABLES
double INTEGRAL = 0;
int V = 0;

//VALDYMO KINTAMIEJI begin
uint8_t SPEED_STOP = 0;
uint8_t SPEED_NORMAL = 30;//80
uint8_t Default_speed = SPEED_NORMAL;//80
uint8_t SPEED_ATTACK2 = 90;//180
uint8_t SPEED_ATTACK = 100;//255

uint8_t SPEED_GO_BACK_LINE = 100;//255             Linijos atsitraukimo greitis
uint8_t SPEED_GO_BACK_LINE_TURN = 100;//           Linijos apsisukimo greitis
uint8_t SPEED_GO_BACK_LINE_TURN2 = 100;//

/// LAIKAI ///////////////////////
const unsigned short TIME_FOR_GO_BACK = 40; //80      Linijos atsitraukimo laikas
const unsigned short TIME_FOR_TURNING = 70; //       Linijos apsisukimo laikas vienam sensoriui
const unsigned short TIME_FOR_TURNING_BOTH = 100;//   Linijos apsisukimo laikas abiem sensoriui
unsigned short TURNING_TIME = TIME_FOR_TURNING;
unsigned long LINE_TIME = 2;

//STATES
byte RUN_STATE = 0;
byte LINE_AVOID_STATE = 0;
byte LAST_SEEN = 0;
byte LAST_STATE = 0;
byte STRATEGY_STATE = 0;

//STATE TIMERS
unsigned long LAST_SEEN_TIME = 0;
unsigned long STRATEGY_START_TIME = 0;
unsigned long TIME_FOR_STRATEGY = 0;

unsigned long TIME_FOR_ATACK_SET = 0;
unsigned long TIME = 0;



// ================ SONY SIRC KOMANDOS ================
#define SONY_PROGRAM_COMMAND 0x7F
#define SONY_START_COMMAND    0x07
#define SONY_STOP_COMMAND     0x08
// READY komanda = 0x06 (ignoruojama)

// ================ EEPROM ================
#define EEPROM_ADDR 0        // Adresas EEPROM, kur saugomas kanalo adresas

// ================ BŪSENOS KINTAMIEJI ================
bool isStarted = false;              // true = gautas START, false = gautas STOP
uint8_t storedAddress = 0;            // Išsaugotas adresas (0x13-0x1D)
bool isProgrammed = false;            // Ar modulis jau užprogramuotas?

// ================ LAIKO VALDYMAS ================
unsigned long lastReceiveTime = 0;
const unsigned long MIN_REPEAT_INTERVAL = 0; // Apsauga nuo triukšmų

bool naudoti_jsumo = true;
int jsumo_pin = A3;

int jsumo;
void setup() {
    Serial.begin(9600);
    robot.begin();
    
    // Get IR receiver pin from Vexor
    uint8_t irPin = robot.getIRPin();

    // Initialize IR receiver
    IrReceiver.begin(irPin);
    pinMode(jsumo_pin,INPUT);
    
    
    robot.reverseSensorSignal(true);   // Use inverted logic (recommended) when sensor use inverted logic signal
     robot.sensorPullUp(true);          // Enable internal pull-ups when sensor use inverted logic signal

    //eeprom_nuskaitymas();
   
    while(true){
     // jsumo_pultelis();
      pultelio_programos();
      if(robot.startSignal()){ robot.useStartModule(true);  break; }
      if(isStarted == true) {  robot.useStartModule(false); robot.motorEnable();  break; }

    }
    
     STRATEGY_START_TIME = millis();
       
    robot.setBlue(255);
     
}

void loop() {

   
    if (millis() - LINE_TIME > TURNING_TIME) LINE_AVOID_STATE = 0;
    if (millis() - STRATEGY_START_TIME > TIME_FOR_STRATEGY) { STRATEGY_STATE = 0; }

    readSensors();
    
    switch (RUN_STATE) {
      case 0:
        switch (LINE_AVOID_STATE) {
          case 0:
            switch (STRATEGY_STATE) {
              case 0: robot.motor(SPEED_NORMAL, SPEED_NORMAL);
                  break;   /// Pagrindinis vaziavimas, nekeisti nieko

                        case 1: robot.motor(-SPEED_ATTACK,SPEED_ATTACK);
                                delay(60);
                                break;
                        
                          
                        case 2: robot.motor(SPEED_ATTACK,SPEED_ATTACK);
                                delay(200);
                                break;
                                
                        case 3: robot.motor(SPEED_ATTACK,-SPEED_ATTACK);
                                delay(60);
                                break;
                                
                        case 4: robot.motor(-SPEED_ATTACK,SPEED_ATTACK);
                                delay(50);

                                
                        case 44: robot.motor(SPEED_ATTACK,180);
                                 delay(200);
                                 break;

                                
                        case 5: TIME_FOR_STRATEGY = 200;
                                robot.motor(SPEED_ATTACK,SPEED_ATTACK);
                                break;
                                                        
                                
                       case 8:  Mega_sumo_taktika();
                                break;  

                       case 10: robot.motor(-SPEED_ATTACK, -SPEED_ATTACK);
                                delay(150);
                                robot.motor(0,0);
                                delay(0);
                                Mega_sumo_taktika();
                                break;

                                   

                // -----------------------
            } break;
          /////////// Linijos atsitraukimas bei  apsisukimas, nekeisti nieko /Taip pat Domas botas/////////////////////////////////
          case 1: robot.motor(SPEED_GO_BACK_LINE_TURN, -SPEED_GO_BACK_LINE_TURN2); break;
          case 2: robot.motor(-SPEED_GO_BACK_LINE_TURN2, SPEED_GO_BACK_LINE_TURN); break;
          case 3: switch (LAST_SEEN) {
              case 0: robot.motor(SPEED_GO_BACK_LINE_TURN, -SPEED_GO_BACK_LINE_TURN2); break;
              case 1: robot.motor(-SPEED_GO_BACK_LINE_TURN2, SPEED_GO_BACK_LINE_TURN); break;
              case 2: robot.motor(SPEED_GO_BACK_LINE_TURN, -SPEED_GO_BACK_LINE_TURN2); break;
            } break;
        }
        INTEGRAL = 0;
        break;


      case 1: robot.motor(-SPEED_GO_BACK_LINE, -SPEED_GO_BACK_LINE);
        delay(TIME_FOR_GO_BACK);
        LINE_AVOID_STATE = 1;
        TIME_FOR_STRATEGY = 0;
        TURNING_TIME = TIME_FOR_TURNING;
        LINE_TIME = millis();
        break;
      case 2: robot.motor(-SPEED_GO_BACK_LINE, -SPEED_GO_BACK_LINE);
        delay(TIME_FOR_GO_BACK);
        LINE_AVOID_STATE = 2;
        TIME_FOR_STRATEGY = 0;
        TURNING_TIME = TIME_FOR_TURNING;
        LINE_TIME = millis();
        break;
      case 3: robot.motor(-SPEED_GO_BACK_LINE, -SPEED_GO_BACK_LINE);
        delay(TIME_FOR_GO_BACK);
        LINE_AVOID_STATE = 2;
        TURNING_TIME = TIME_FOR_TURNING_BOTH;
        TIME_FOR_STRATEGY = 0;
        LINE_TIME = millis();
        break;
      //// ----------------------------------------------------------------------- ///////////////
      /// Priekiniu sensoriu case varianta cia galima kaip nori daryti ///////////////////////////////
      case 4: robot.motor(SPEED_ATTACK, -SPEED_ATTACK);
        STRATEGY_START_TIME = millis();
        TIME_FOR_STRATEGY = 125;
        break;

      case 5: robot.motor(SPEED_ATTACK, -SPEED_ATTACK);
        STRATEGY_START_TIME = millis();
        TIME_FOR_STRATEGY = 50;
        break;

      case 6: robot.motor(SPEED_ATTACK, SPEED_ATTACK); // Ataka kai mato centras
         delay(10);
        break;

      case 7: robot.motor(-SPEED_ATTACK, SPEED_ATTACK);
        STRATEGY_START_TIME = millis();
        TIME_FOR_STRATEGY = 50;
        break;

      case 8: robot.motor(-SPEED_ATTACK, SPEED_ATTACK);
        STRATEGY_START_TIME = millis();
        TIME_FOR_STRATEGY = 125;
        break;
        //////////////////////////////////////////////////////////////////////////////////////////
    }
 
}
void readSensors() {
    line_sum = robot.readLineSensors();
    sharp_sum = robot.readFrontSensors();
    //jsumo_pultelis(); 
     
 switch (line_sum) {
    case 0b10: RUN_STATE = 2; break;  // 1
    case 0b01: RUN_STATE = 1; break;  // 2
    case 0b11: RUN_STATE = 3; break;  // 3
    case 0b00: 
      switch (sharp_sum) {
          case 0b10000: RUN_STATE = 4; break; // kairė 90 
          case 0b01000: RUN_STATE = 5; break; // kairė 45
          case 0b11000: RUN_STATE = 5; break; // kairė 90 + kaire 45
          case 0b11100: RUN_STATE = 5; break; // kairė 90 + kaire 45 + centras
          
          case 0b01100: RUN_STATE = 6; break; // centras + kairė 45
          case 0b00100: RUN_STATE = 6; break; // centras (tas pats)
          case 0b01110: RUN_STATE = 6; break; // centras + abi pusės (tas pats)
          case 0b00110: RUN_STATE = 6; break; // centras + dešinė 45

          case 0b00111: RUN_STATE = 7; break; // centras + dešinė 45 + desine 90
          case 0b00011: RUN_STATE = 7; break; // dešinė 45 + desine 90
          case 0b00010: RUN_STATE = 7; break; // dešinė 45 (anksčiau kairė 45)
          case 0b00001: RUN_STATE = 8; break; // dešinė 90 (anksčiau kairė 90)

          /////////////////// Anti flag //////////////////////////////////////
          case 0b01111: RUN_STATE = 7; break; // kaire 45 + centras + dešinė 45 + desine 90
          case 0b11110: RUN_STATE = 7; break; // kaire 90 + kaire 45 + centras + dešinė 45
      
          case 0b00000: RUN_STATE = 0; break;  // visi nemato (anksčiau nei vienas nematė)
       }
     break;
  }
}
