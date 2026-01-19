#define GAZ_PIN A0
#define BUZZER 8
#define BUTTON 7

#define PRAG_GAZ 400
#define CONFIRMARE_MS 3000   

unsigned long timpStartGaz = 0;
bool alarmaActiva = false;
bool muted = false;
/
void setup() {
  pinMode(BUZZER, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  Serial.begin(9600);

  Serial.println("Sistem alarma gaz");
}

void loop() {
  int gaz = analogRead(GAZ_PIN);
  unsigned long acum = millis();


  Serial.print("Gaz: ");
  Serial.print(gaz);
  Serial.print(" | Alarma: ");
  Serial.print(alarmaActiva ? "ON" : "OFF");
  Serial.print(" | Mute: ");
  Serial.println(muted ? "ON" : "OFF");


  if (digitalRead(BUTTON) == LOW) {
    muted = !muted;
    delay(400);
  }


  if (gaz > PRAG_GAZ) {
    if (timpStartGaz == 0) {
      timpStartGaz = acum;  
    }
    if ((acum - timpStartGaz) >= CONFIRMARE_MS) {
      alarmaActiva = true;
    }
  } else {
    timpStartGaz = 0;
    alarmaActiva = false;
  }

  if (alarmaActiva && !muted) {
    tone(BUZZER, 2000);
  } else {
    noTone(BUZZER);
  }

  delay(300);
}
