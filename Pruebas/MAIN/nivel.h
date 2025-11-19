#ifndef nivel
#define nivel
#define TRIG_PIN 12
#define ECHO_PIN 13

void setupNivel(){
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

int loopNivel(){
  long duration;
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);
  int litros = (-3.96*duration) + 4526.87;
  delay(500);
  return litros;
} 
#endif
