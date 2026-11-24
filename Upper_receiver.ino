
#include <Arduino.h>
#include <U8x8lib.h>

#define RX_PIN 47
#define VEXT_PIN 36
#define TAM_PAQUETE 20

U8X8_SSD1306_128X64_NONAME_SW_I2C oled(18, 17, 21);

uint8_t buffer[TAM_PAQUETE];
uint8_t posicion = 0;
char valores[5][5];

void procesarPaquete() {
  for (int i = 0; i < 5; i++) {
    memcpy(valores[i], &buffer[i * 4], 4);
    valores[i][4] = '\0';
  }
  oled.clearDisplay();
  oled.setFont(u8x8_font_chroma48medium8_r);
  oled.drawString(0, 0, "RECIBIDO:");
  oled.drawString(0, 1, "----------------");
  char linea[17];
  snprintf(linea, sizeof(linea), "Cond: %s", valores[0]);
  oled.drawString(0, 2, linea);
  snprintf(linea, sizeof(linea), "Temp: %s", valores[1]);
  oled.drawString(0, 3, linea);
  snprintf(linea, sizeof(linea), "Turb: %s", valores[2]);
  oled.drawString(0, 4, linea);
  snprintf(linea, sizeof(linea), "pH: %s", valores[3]);
  oled.drawString(0, 5, linea);
  snprintf(linea, sizeof(linea), "DO: %s", valores[4]);
  oled.drawString(0, 6, linea);
  oled.drawString(0, 7, "UART: 9600 OK");
}

void setup() {
  Serial.begin(115200);

  pinMode(VEXT_PIN, OUTPUT);
  digitalWrite(VEXT_PIN, LOW);
  delay(100);

  oled.begin();
  oled.setPowerSave(0);
  oled.setFlipMode(1);
  oled.setContrast(255);
  oled.clearDisplay();
  oled.setFont(u8x8_font_chroma48medium8_r);
  oled.drawString(0, 2, "Esperando datos");
  oled.drawString(0, 4, "GPIO47 9600baud");

  Serial1.begin(9600, SERIAL_8N1, RX_PIN, -1);}

void loop() {
  while (Serial1.available()) {
    uint8_t dato = Serial1.read();
    buffer[posicion++] = dato;

    if (posicion >= TAM_PAQUETE) {
      procesarPaquete();
      posicion = 0;}}}