#include <LiquidCrystal.h>

// Imposta true per mutare tutti i suoni, false per tenerli attivi
const bool muto = false;

// Pin collegati al display LCD 1602 (modalità 4-bit)
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Sensori a fotocellula IR (es. E18-D80NK)
const int sensor1 = 9;   // t_inizio
const int sensor2 = 10;  // t_fine

// Buzzer e pulsante di reset
const int pinBuzzer = 7;
const int pinReset = 6;

// Variabili per il calcolo e la formattazione del tempo
char cronometro[21];
unsigned long int tempo0 = 0;
unsigned long int tempo = 0;
int m = 0;
int s = 0;
int ms = 0;
bool reset = true;

void suona(unsigned int frequenza, unsigned long durata) {
  if (!muto) {
    tone(pinBuzzer, frequenza, durata);
  }
}

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);

  pinMode(sensor1, INPUT);
  pinMode(sensor2, INPUT);
  pinMode(pinReset, INPUT);

  // Schermata iniziale
  lcd.setCursor(1, 0);
  lcd.print("FOTOCRONOMETRO");
  lcd.setCursor(0, 1);
  
  delay(1000);

  // Tono di avvio
  suona(1000, 100);
  delay(100);
  suona(1200, 100);
  delay(100);
  suona(1400, 100);
  delay(1000);

  lcd.clear();
}

void loop() {
  lcd.setCursor(0, 0);
  lcd.print("Tempo (m, s, ms)");
  lcd.setCursor(0, 1);

  // Avvio del cronometro al rilevamento
  if ((digitalRead(sensor2) == HIGH) && reset && (digitalRead(sensor1) == LOW)) {
    tempo0 = millis();
    suona(1300, 300);

    while (digitalRead(sensor2) == HIGH) {
      tempo = millis() - tempo0;
      m = tempo / 60000;
      s = (tempo / 1000) - (60 * m);
      ms = tempo % 1000;

      sprintf(cronometro, "t=%02d:%02d.%03d", m, s, ms);
      lcd.setCursor(0, 1);
      lcd.print(cronometro);
      Serial.println(cronometro);
      reset = false;
    }

    suona(1300, 200);
    delay(200);
    suona(800, 300);
  }

  // Pulsante di reset cronometro
  if (digitalRead(pinReset) == HIGH) {
    reset = true;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Tempo (m, s, ms)");
    lcd.setCursor(0, 1);

    suona(1600, 100);
    delay(100);
    suona(1400, 100);
    delay(100);
    suona(1200, 100);
  }
}
