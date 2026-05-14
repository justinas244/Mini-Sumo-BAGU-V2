bool pusiu_state = false;
unsigned long paiesku_buves = 0;
const long sukimosi_intervalas = 200;

bool push_state = false;
unsigned long judejimo_buves = 0;
int laukimo_laikas = 3000;
int judejimo_laikas = 100;

int intervalas_3kg = laukimo_laikas;


void Mega_sumo_taktika() {
  robot.motor(SPEED_NORMAL, SPEED_NORMAL);
  delay(judejimo_laikas);
  robot.motor(0, 0);
  delay(1);
  judejimo_buves = millis();

  bool reikia_atgal = false;
  int judejimo_skaicius = 1;

 int judesiai = 0;

  while (true) {

    readSensors();

    if (RUN_STATE != 0) {
      break;
    }
    if (millis() - judejimo_buves >= intervalas_3kg) {
      judejimo_buves = millis();
      if (push_state == false) {
        push_state = true;
        intervalas_3kg = judejimo_laikas;
        if (judejimo_skaicius == 2) {
          robot.motor(-SPEED_NORMAL, -SPEED_NORMAL);
          judejimo_skaicius = 0;
          
        }
        else {
          robot.motor(SPEED_NORMAL, SPEED_NORMAL);
          judejimo_skaicius++;
        }
      }
      else {
        push_state = false;
        robot.motor(0, 0);
        intervalas_3kg = laukimo_laikas;
      }
      judesiai++;
    }
    if(judesiai >=20){ break;}
  }

}

void paieska() {
  paiesku_buves = millis();

  while (true) {
    readSensors();
    if (millis() - paiesku_buves >= sukimosi_intervalas) {
      paiesku_buves = millis();
      if (pusiu_state == false) {
        pusiu_state = true;
        robot.motor(60, -20);
      } else {
        pusiu_state = false;
        robot.motor(-20, 60);
      }
    }
    if (RUN_STATE != 0) {
      break;
    }
  }
}
