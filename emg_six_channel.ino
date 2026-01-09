double rawValue[6];
double filteredValue[6];

const int EMG_PINS[6] = {A0, A1, A2, A3, A4, A5};
const int N = 20;

int buffer[6][N];
int idx = 0;
long sum[6] = {0,0,0,0,0,0};

bool csvMode = true;   // TRUE = CSV output

void setup() {
  Serial.begin(9600);

  if (csvMode) {
    Serial.println("time_ms,L_FCU,L_PT,L_BB,R_FCU,R_PT,R_BB");
  }
}

void loop() {

  for(int i=0;i<6;i++) {
    rawValue[i] = analogRead(EMG_PINS[i]);

    sum[i] -= buffer[i][idx];
    buffer[i][idx] = rawValue[i];
    sum[i] += buffer[i][idx];

    filteredValue[i] = sum[i] / N;
  }

  idx = (idx + 1) % N;

  if(csvMode) {
    Serial.print(millis());

    for(int i=0;i<6;i++) {
      Serial.print(",");
      Serial.print(filteredValue[i]);
    }
    Serial.println();
  }

  delay(3);   // ≈333 Hz sampling
}
