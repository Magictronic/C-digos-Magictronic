// Luces navideñas musicales - Magictronic
// Arduino Nano + transistor 2N7000 + zumbador pasivo + una resistencia de 47 ohm.
// La tira tiene solo dos cables:
//   5V -> resistencia de 47 ohm -> cable 1
//   cable 2 -> drenador del transistor (fuente a GND, compuerta al pin 4)
// Una sola lista controla la música y las luces.

const int ZUMBADOR = 8;                      // zumbador PASIVO
const int LUCES    = 4;                      // compuerta del transistor

const int TONOS[]  = {523, 587, 659, 698, 784};
enum { DO, RE, MI, FA, SOL };

const int TIEMPO   = 300;                    // milisegundos por tiempo
const int SILENCIO = 50;                     // pausa entre nota y nota

struct Nota { byte cual; float dura; };

const Nota LISTA[] = {                       // coro de Jingle Bells
  {MI,1},{MI,1},{MI,2},   {MI,1},{MI,1},{MI,2},
  {MI,1},{SOL,1},{DO,1.5},{RE,0.5},{MI,4},
  {FA,1},{FA,1},{FA,1.5},{FA,0.5},
  {FA,1},{MI,1},{MI,1},{MI,0.5},{MI,0.5},
  {MI,1},{RE,1},{RE,1},{MI,1},{RE,2},{SOL,2},
  {MI,1},{MI,1},{MI,2},   {MI,1},{MI,1},{MI,2},
  {MI,1},{SOL,1},{DO,1.5},{RE,0.5},{MI,4},
  {FA,1},{FA,1},{FA,1.5},{FA,0.5},
  {FA,1},{MI,1},{MI,1},{MI,0.5},{MI,0.5},
  {SOL,1},{SOL,1},{FA,1},{RE,1},{DO,4}
};
const int CANTIDAD = sizeof(LISTA) / sizeof(LISTA[0]);

void setup() {
  pinMode(LUCES, OUTPUT);
}

void loop() {
  for (int i = 0; i < CANTIDAD; i++) {
    Nota n = LISTA[i];
    tone(ZUMBADOR, TONOS[n.cual]);           // suena la nota
    digitalWrite(LUCES, HIGH);               // y se encienden las luces
    delay(n.dura * TIEMPO - SILENCIO);
    noTone(ZUMBADOR);                        // silencio cortito
    digitalWrite(LUCES, LOW);
    delay(SILENCIO);
  }
  delay(1500);
}
