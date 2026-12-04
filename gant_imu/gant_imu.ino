
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

const int NB_DOIGTS = 5;
const int PINS_FLEX[NB_DOIGTS] = {36, 39, 34, 35, 32};
const char* NOMS_DOIGTS[NB_DOIGTS] = {"pouce", "index", "majeur", "annulaire", "auriculaire"};

const bool SENS_INVERSE = false;   // true si la valeur diminue quand le doigt se plie
const int MARGE = 80;              // hysteresis autour du seuil 
const int NB_CONFIRMATIONS = 5;    

int valMin[NB_DOIGTS], valMax[NB_DOIGTS], seuil[NB_DOIGTS];

bool plie[NB_DOIGTS] = {false};
int compteur[NB_DOIGTS] = {0};

// Messages : [doigt][orientation]  0 = main a plat / neutre, 1 = main levee, 2 = main baissee
const char* MESSAGES[NB_DOIGTS][3] = {
  {"Bonjour",  "Merci",    "Au revoir"},
  {"Oui",      "S'il vous plait", "Desole"},
  {"Non",      "Aide",     "Stop"},
  {"J'ai faim","J'ai soif","Toilettes"},
  {"Urgence",  "Medecin",  "Famille"}
};

int lireFlex(int i) {
  // Moyenne de 8 lectures pour reduire le bruit
  long somme = 0;
  for (int k = 0; k < 8; k++) somme += analogRead(PINS_FLEX[i]);
  return (int)(somme / 8);
}

void calibrer() {
  Serial.println("CALIBRATION : pendant 6 s, ouvre et ferme la main plusieurs fois");
  for (int i = 0; i < NB_DOIGTS; i++) { valMin[i] = 4095; valMax[i] = 0; }
  unsigned long debut = millis();
  while (millis() - debut < 6000) {
    for (int i = 0; i < NB_DOIGTS; i++) {
      int v = lireFlex(i);
      if (v < valMin[i]) valMin[i] = v;
      if (v > valMax[i]) valMax[i] = v;
    }
    delay(10);
  }
  for (int i = 0; i < NB_DOIGTS; i++) {
    seuil[i] = (valMin[i] + valMax[i]) / 2;
    Serial.printf("%s : min=%d max=%d seuil=%d\n", NOMS_DOIGTS[i], valMin[i], valMax[i], seuil[i]);
  }
  Serial.println("Calibration terminee");
}

// Orientation a partir de l'accelerometre 
// 0 = neutre, 1 = main levee, 2 = main baissee
int lireOrientation() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  float ax = a.acceleration.x, ay = a.acceleration.y, az = a.acceleration.z;
  float pitch = atan2(-ax, sqrt(ay * ay + az * az)) * 180.0 / PI;
  if (pitch > 40)  return 1;
  if (pitch < -40) return 2;
  return 0;
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  if (!mpu.begin()) {
    Serial.println("IMU introuvable : verifier le cablage I2C (SDA, SCL, alimentation)");
    while (true) delay(1000);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);   
  delay(100);
  calibrer();
}

void loop() {
  int orientation = lireOrientation();

  if (orientation == 0) {
    for (int i = 0; i < NB_DOIGTS; i++) { plie[i] = false; compteur[i] = 0; }
    delay(20);
    return;
  }

  for (int i = 0; i < NB_DOIGTS; i++) {
    int v = lireFlex(i);
    bool voudraitPlie = plie[i];

 
    bool depasseHaut = SENS_INVERSE ? (v < seuil[i] - MARGE) : (v > seuil[i] + MARGE);
    bool depasseBas  = SENS_INVERSE ? (v > seuil[i] + MARGE) : (v < seuil[i] - MARGE);
    if (!plie[i] && depasseHaut) voudraitPlie = true;
    if (plie[i] && depasseBas)   voudraitPlie = false;

  
    if (voudraitPlie != plie[i]) {
      compteur[i]++;
      if (compteur[i] >= NB_CONFIRMATIONS) {
        plie[i] = voudraitPlie;
        compteur[i] = 0;
        if (plie[i]) {
          Serial.printf("[%s plie | orientation %d] -> %s\n",
                        NOMS_DOIGTS[i], orientation, MESSAGES[i][orientation]);
        }
      }
    } else {
      compteur[i] = 0;
    }
  }
  delay(20);  
}
