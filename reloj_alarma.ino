// Reloj con alarma programable - Magictronic
// Librerias: RTClib (Adafruit) y TM1637 (Avishay Orpaz)
#include <Wire.h>
#include <EEPROM.h>
#include <RTClib.h>
#include <TM1637Display.h>

const byte CLK = 2, DIO = 3, MODO = 4, MAS = 5, ZUMBADOR = 6;

RTC_DS3231 rtc;
TM1637Display pantalla(CLK, DIO);

byte alarmaH, alarmaM;
byte ajuste = 0;            // 0 = reloj, 1 = hora, 2 = minutos
int ultimoMinuto = -1;
bool sonando = false;
unsigned long inicioAlarma, finNota;
byte nota = 0;

// "Auld Lang Syne": frecuencia (Hz) y duracion (ms)
const int melodia[][2] = {
  {523, 400}, {698, 600}, {698, 200}, {698, 400}, {880, 400},
  {784, 600}, {698, 200}, {784, 400}, {880, 400},
  {698, 600}, {698, 200}, {880, 400}, {1047, 400}, {1175, 1200}
};
const byte NOTAS = sizeof(melodia) / sizeof(melodia[0]);

// Devuelve true una sola vez por cada pulsacion
bool pulsado(byte pin) {
  static bool antes[2] = {HIGH, HIGH};
  static unsigned long cambio[2] = {0, 0};
  byte i = pin - MODO;
  bool ahora = digitalRead(pin);
  if (ahora != antes[i] && millis() - cambio[i] > 40) {
    antes[i] = ahora;
    cambio[i] = millis();
    return ahora == LOW;
  }
  return false;
}

void mostrar(byte h, byte m, bool puntos) {
  pantalla.showNumberDecEx(h * 100 + m, puntos ? 0b01000000 : 0, true);
}

void tocarMelodia() {
  if ((long)(millis() - finNota) < 0) return;
  tone(ZUMBADOR, melodia[nota][0], melodia[nota][1] * 9L / 10);
  finNota = millis() + melodia[nota][1];
  nota = (nota + 1) % NOTAS;
}

void setup() {
  pinMode(MODO, INPUT_PULLUP);
  pinMode(MAS, INPUT_PULLUP);
  pantalla.setBrightness(5);

  if (!rtc.begin()) {                       // No encuentra el DS3231
    pantalla.showNumberDec(9999);
    while (true) {}
  }
  // Si el modulo perdio la hora, toma la de la computadora al compilar
  if (rtc.lostPower()) rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  alarmaH = EEPROM.read(0);
  alarmaM = EEPROM.read(1);
  if (alarmaH > 23 || alarmaM > 59) alarmaH = alarmaM = 0;   // 00:00
}

void loop() {
  DateTime t = rtc.now();
  bool modo = pulsado(MODO), mas = pulsado(MAS);
  bool parpadeo = (millis() / 500) % 2;

  // Suena justo cuando el reloj llega a la hora de la alarma
  if (t.minute() != ultimoMinuto) {
    if (ultimoMinuto != -1 && ajuste == 0 &&
        t.hour() == alarmaH && t.minute() == alarmaM) {
      sonando = true;
      nota = 0;
      inicioAlarma = finNota = millis();
    }
    ultimoMinuto = t.minute();
  }

  if (sonando) {
    tocarMelodia();
    mostrar(t.hour(), t.minute(), parpadeo);
    if (modo || mas || millis() - inicioAlarma > 60000UL) {
      sonando = false;
      noTone(ZUMBADOR);
    }
    return;
  }

  if (modo) {
    ajuste = (ajuste + 1) % 3;
    if (ajuste == 0) {                      // Guarda la alarma
      EEPROM.update(0, alarmaH);
      EEPROM.update(1, alarmaM);
    }
  }
  if (mas && ajuste == 1) alarmaH = (alarmaH + 1) % 24;
  if (mas && ajuste == 2) alarmaM = (alarmaM + 1) % 60;

  if (ajuste == 0) {
    mostrar(t.hour(), t.minute(), parpadeo);
  } else if (parpadeo) {
    mostrar(alarmaH, alarmaM, true);
  } else if (ajuste == 1) {                 // Parpadea la hora
    pantalla.showNumberDecEx(alarmaM, 0b01000000, true, 2, 2);
    const uint8_t vacio[2] = {0, 0b10000000};
    pantalla.setSegments(vacio, 2, 0);
  } else {                                  // Parpadean los minutos
    pantalla.showNumberDecEx(alarmaH, 0b01000000, true, 2, 0);
    const uint8_t vacio[2] = {0, 0};
    pantalla.setSegments(vacio, 2, 2);
  }
}
