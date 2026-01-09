double rawValue = 0;
double filteredValue = 0;

const int EMG_PIN = A0;
const int N = 20;
int buffer[N] = {0};
int idx = 0;
long sum = 0;

int threshold = 300;
int pulse_count = 0;

bool csvMode = false;   // <-- set TRUE for CSV, FALSE for normal plotter

void setup() {
  Serial.begin(9600);
  pinMode(EMG_PIN, INPUT);

  if (csvMode) {
    Serial.println("time_ms,raw,filtered");
  }
}

void loop() {
  signal_detect();
}

void signal_detect() {

  rawValue = analogRead(EMG_PIN);

  sum -= buffer[idx];
  buffer[idx] = rawValue;
  sum += buffer[idx];
  idx = (idx + 1) % N;
  filteredValue = sum / N;

  if (csvMode == false) {
    // NORMAL SERIAL PLOTTER MODE (your original behaviour)
    Serial.println(filteredValue);
  } else {
    // CSV MODE
    Serial.print(millis());
    Serial.print(",");
    Serial.print(rawValue);
    Serial.print(",");
    Serial.println(filteredValue);
  }

  delay(3);
}
