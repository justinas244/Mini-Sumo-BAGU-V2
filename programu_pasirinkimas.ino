
int selectedProgram = -1;
unsigned long programos_check[3] = {0x1A, 0x16, 0x1C};

unsigned long programCodes[][3] = {  /// pultelio programu kodai hex formatu
  {0x41, 0x1, 0x45 },  // 1 programa
  {0x49, 0x2, 0x46},  // 2 programa
  {0x59, 0x3, 0x47},  // 3 programa
  {0x42, 0x4, 0x44},  // 4 programa
  {0x4A, 0x5, 0x50},  // 5 programa
  {0x5A, 0x6, 0x43},  // 6 programa
  {0x40, 0x7, 0x7},  // 7 programa
  {0x48, 0x8, 0x15},  // 8 programa
  {0x58, 0x9, 0x9},  // 9 programa
  {0x5C, 0x55, 0x55},  // 10 programa
  // čia galite įtraukti kitų programų kodus
};

void pultelio_programos() {

  if (IrReceiver.decode()) {

    auto &data = IrReceiver.decodedIRData;

    // Filtruojam triukšmą
    if (data.protocol != UNKNOWN && data.command != 0&& data.protocol == NEC) {

      // uint32_t codeValue = data.command;
      // Jei reikia tik command:
      uint16_t codeValue = data.command;

      // Tikriname ar kodas atitinka kurią nors programą
      for (int i = 0; i < sizeof(programCodes) / sizeof(programCodes[0]); i++) {

        if (codeValue == programCodes[i][0] ||
            codeValue == programCodes[i][1] ||
            codeValue == programCodes[i][2]) {

          selectedProgram = i;
          break;
        }
      }


      if (selectedProgram != -1) {

         robot.ledOff(); 

        STRATEGY_STATE = selectedProgram + 1;

        Serial.print("Program ");
        Serial.print(STRATEGY_STATE);
        Serial.println(" veiksmai");
      }
      else {

        Serial.println("Pradinis vaziavimas");
        STRATEGY_STATE = 0;
        robot.setRed(255);
      }
      // Strategijos patvirtinimo mygtukas
      if (codeValue == programos_check[0] ||
          codeValue == programos_check[1] ||
          codeValue == programos_check[2]) {

        Serial.print("Pasirinkta strategija: ");
        Serial.println(STRATEGY_STATE);

        if (STRATEGY_STATE != 0) {
           robot.ledBlink(500,STRATEGY_STATE,COLOR_BLUE); // blyksejimas tiek kartu kiek yra srategiju
          }
        }
    }

    IrReceiver.resume();  // būtina!
  }

}
