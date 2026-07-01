
const short PIR_PIN = 5;
const unsigned int MINUTE_BEFORE_INACTIVITY = 2;

unsigned long time = 0; 
bool isDetected = false;

unsigned long milis_to_min(const unsigned long t){
  return t / 1000 / 60;
}

void setup() {
  Serial.begin(9600);
  Serial.println("=== PIR Captor ===");
  pinMode(PIR_PIN, INPUT);
  Serial.println("Listening the PIR captor on port: " + String(PIR_PIN));
}

void loop() {
  if(digitalRead(PIR_PIN)){
    // logic when someone is detected
    if(!isDetected){ // Called only ones when someone is detected
      isDetected = true;
      time = 0;
      Serial.println("Movement detected !");      
    }
  }

  if(isDetected){
    time += millis(); // Add elapsed time
    if(milis_to_min(time) > MINUTE_BEFORE_INACTIVITY){ // Check for inactivity 
      isDetected = false;
      time = 0;
      Serial.println("Nobody was detected during: " + String(MINUTE_BEFORE_INACTIVITY) + ". Reseting.");
    }  
  }


}
