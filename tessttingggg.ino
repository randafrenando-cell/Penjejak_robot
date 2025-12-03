/*
 * Program Uji Robot Penjejak Suara (3 Sensor MAX9814)
 * Metode: Amplitudo Comparison (max-min)
 * ESP32 + L298N + 3 Sensor Suara + LED Indikator Arah
 */

// === PIN MOTOR (sesuai penelitian) ===
const int in1 = 14;
const int in2 = 27;
const int in3 = 26;
const int in4 = 25;
const int enA = 12;
const int enB = 33;

// === PIN SENSOR SUARA (MAX9814) ===
const int micKiri  = 34;
const int micDepan = 36;
const int micKanan = 35;

// === LED ARAH ===
const int ledKiri  = 23;
const int ledDepan = 22;
const int ledKanan = 21;

// === Variabel Sampling ===
const int sample_window = 2000; 
int kiri_min, kiri_max;
int depan_min, depan_max;
int kanan_min, kanan_max;

int ampKiri, ampDepan, ampKanan;

unsigned long startTime;

void setup() {
  Serial.begin(115200);
  Serial.println("=== Uji Sistem Penjejak Suara (3 Mic) ===");

  // Motor
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  ledcAttachChannel(enA, 5000, 8, 0);
  ledcAttachChannel(enB, 5000, 8, 1);

  // LED
  pinMode(ledKiri, OUTPUT);
  pinMode(ledDepan, OUTPUT);
  pinMode(ledKanan, OUTPUT);

  stopMotor();
}

void loop() {

  stopMotor();  
  digitalWrite(ledKiri, LOW);
  digitalWrite(ledDepan, LOW);
  digitalWrite(ledKanan, LOW);
  delay(300);

  kiri_min = depan_min = kanan_min = 4095;
  kiri_max = depan_max = kanan_max = 0;

  startTime = millis();
  Serial.println("\nMulai Sampling...");

  while (millis() - startTime < sample_window) {
    int vkiri  = analogRead(micKiri);
    int vdepan = analogRead(micDepan);
    int vkanan = analogRead(micKanan);

    kiri_min  = min(vkiri, kiri_min);
    kiri_max  = max(vkiri, kiri_max);

    depan_min = min(vdepan, depan_min);
    depan_max = max(vdepan, depan_max);

    kanan_min = min(vkanan, kanan_min);
    kanan_max = max(vkanan, kanan_max);
  }

  ampKiri  = kiri_max  - kiri_min;
  ampDepan = depan_max - depan_min;
  ampKanan = kanan_max - kanan_min;

  Serial.println("=== Hasil Amplitudo ===");
  Serial.print("Kiri : ");  Serial.println(ampKiri);
  Serial.print("Depan: ");  Serial.println(ampDepan);
  Serial.print("Kanan: "); Serial.println(ampKanan);

  int threshold = 200;
  int delta = 80;

  // === KEPUTUSAN & LED ===
  if (ampKiri < threshold && ampDepan < threshold && ampKanan < threshold) {
    Serial.println("Tidak ada suara kuat → STOP");
    stopMotor();
    digitalWrite(ledKiri, LOW);
    digitalWrite(ledDepan, LOW);
    digitalWrite(ledKanan, LOW);
    return;
  }

  if (ampKiri > ampKanan + delta && ampKiri > ampDepan + delta) {
    Serial.println("➡ Suara dari KIRI");
    turnLeft();
    digitalWrite(ledKiri, HIGH);
    digitalWrite(ledDepan, LOW);
    digitalWrite(ledKanan, LOW);
  }
  else if (ampKanan > ampKiri + delta && ampKanan > ampDepan + delta) {
    Serial.println("➡ Suara dari KANAN");
    turnRight();
    digitalWrite(ledKanan, HIGH);
    digitalWrite(ledDepan, LOW);
    digitalWrite(ledKiri, LOW);
  }
  else if (ampDepan > ampKiri + delta && ampDepan > ampKanan + delta) {
    Serial.println("⬆ Suara dari DEPAN");
    forward();
    digitalWrite(ledDepan, HIGH);
    digitalWrite(ledKiri, LOW);
    digitalWrite(ledKanan, LOW);
  }
  else {
    Serial.println("⬆ Suara samar → maju pelan (MODE SAMAR)");
    forwardSlow();

    // 🔥 MODE SAMAR — KETIGA LED MENYALA
    digitalWrite(ledKiri, HIGH);
    digitalWrite(ledDepan, HIGH);
    digitalWrite(ledKanan, HIGH);
  }

  delay(600);
}

// === FUNGSI MOTOR ===
void forward() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
  ledcWrite(enA, 200);
  ledcWrite(enB, 200);
}

void forwardSlow() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
  ledcWrite(enA, 140);
  ledcWrite(enB, 140);
}

void turnLeft() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);  digitalWrite(in4, LOW);
  ledcWrite(enA, 200);
  ledcWrite(enB, 200);
}

void turnRight() {
  digitalWrite(in1, LOW);  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
  ledcWrite(enA, 200);
  ledcWrite(enB, 200);
}

void stopMotor() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
  ledcWrite(enA, 0);
  ledcWrite(enB, 0);
}
