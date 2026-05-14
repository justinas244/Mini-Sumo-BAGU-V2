 unsigned long kodukai[][3] = {  /// pultelio programu kodai hex formatu
  {0xD, 0xD, 0xD },  // 1 programa
  {0x1, 0x1, 0x1},  // 2 programa
  {0x2, 0x2, 0x2},  // 3 programa
  {0x3, 0x3, 0x3},  // 4 programa
  {0x4, 0x4, 0x4},  // 5 programa
  {0x5, 0x5, 0x5},  // 6 programa
};

 void jsumo_pultelis(){
  
   if (IrReceiver.decode()) {

    auto &data = IrReceiver.decodedIRData;

    // Filtruojam triukšmą
    if (data.protocol != UNKNOWN && data.command != 0&& data.protocol == SONY) {

      // uint32_t codeValue = data.command;
      // Jei reikia tik command:
      uint16_t codeValue = data.command;

      // Tikriname ar kodas atitinka kurią nors programą

        if (codeValue == kodukai[0][0]){
          robot.ledBlinkHex(400,5, 0xFFA500);
          Serial.println("Programavimas");
        }
         else if (codeValue == kodukai[3][0]){
          robot.ledBlinkHex(400,5, 0xFFA500);
          Serial.println("Programavimas");
        }
        
        else if(codeValue == kodukai[1][0] ){
          isStarted = true;
          Serial.println("Start");
        }
        else if(codeValue == kodukai[4][0] ){
          isStarted = true;
          Serial.println("Start");
        }
        
        else if(codeValue == kodukai[2][0] ){
          Serial.println("Stop");
          isStarted = false;
        }
        else if(codeValue == kodukai[5][0] ){
          Serial.println("Stop");
          isStarted = false;
        }
    }
   } 
 }
 
void eeprom_nuskaitymas(){
   // ===== BANDOME NUSKAITYTI ADRESĄ IŠ EEPROM =====
  storedAddress = EEPROM.read(EEPROM_ADDR);
  // Tikriname, ar adresas galiojantis (0x13-0x1D)
  if (storedAddress >= 0x13 && storedAddress <= 0x1D) {
    isProgrammed = true;
    Serial.print(F("Rastas užprogramuotas adresas: 0x"));
    Serial.print(storedAddress, HEX);
    Serial.print(F(" ("));
    Serial.print(storedAddress, DEC);
    Serial.println(F(")"));
  } else {
    Serial.println(F("Nėra užprogramuoto adreso. Laukiama programavimo signalo..."));
    isProgrammed = false;
    storedAddress = 0;
  }
  
}
