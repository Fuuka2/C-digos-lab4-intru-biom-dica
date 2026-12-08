extern const uint32_t N_SEMG;
extern const uint32_t FS_SEMG;
extern const uint8_t SEMG[];

const int PIN_SALIDA = 13;
const int TH_ALTO    = 185;   // Umbral superior 
const int TH_BAJO    = 172;   // Umbral inferior 

bool estado = false;
uint32_t idx = 0;

void setup() {
  pinMode(PIN_SALIDA, OUTPUT);
  digitalWrite(PIN_SALIDA, estado ? HIGH : LOW);
  Serial.begin(115200);
}

void loop() {
  int lectura = SEMG[idx];

  if (!estado && lectura >= TH_ALTO) {
    estado = true;
  } else if (estado && lectura <= TH_BAJO) {
    estado = false;
  }

  digitalWrite(PIN_SALIDA, estado ? HIGH : LOW);

  Serial.print("sEMG:");
  Serial.print(lectura);
  Serial.print(",Alto:");
  Serial.print(TH_ALTO);
  Serial.print(",Bajo:");
  Serial.print(TH_BAJO);
  Serial.print(",Estado:");
  Serial.println(estado ? 25 : 0);

  idx++;
  if (idx >= N_SEMG) {
    idx = 0;
  }

  delay(15);
}