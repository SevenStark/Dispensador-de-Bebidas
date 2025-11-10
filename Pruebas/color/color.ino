#define color 39

void setup() {
  Serial.begin(115200);
  pinMode(color, INPUT);
}

void loop() {
  int x = analogRead(color);
  Serial.println(x/30);    
  delay(1000);
}
