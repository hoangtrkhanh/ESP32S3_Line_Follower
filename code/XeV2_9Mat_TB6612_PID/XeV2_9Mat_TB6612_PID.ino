// Copyright (c) 2026 Hoang Trong Khanh - https://github.com/hoangtrkhanh/ESP32S3_Line_Follower
// Giay phep: CC BY-NC-SA 4.0 (https://creativecommons.org/licenses/by-nc-sa/4.0/) - xem file LICENSE.
// Duoc hoc, sua va chia se, KHONG duoc dung vao muc dich thuong mai. Khi dung lai hoac sua doi,
// PHAI giu nguyen 3 dong tren (ten tac gia + link) va chia se ban sua voi cung giay phep.
//
// XeV2 - 9 mat + TB6612FNG - PID do line co ban (ESP32-S3)
// Chi co: doc 9 mat -> CAL -> tinh vi tri line -> PID -> 2 motor.
//
// Cach dung:
//   1. Bam CAL: den CAL sang 3 giay, ke tay dua xe qua lai tren line cho moi mat thay ca trang va den.
//   2. Bam START: xe chay. Bam START lan nua: xe dung.
//   3. Mo Serial Monitor 115200 de xem gia tri mat va vi tri line.

// ======================== CHAN (PCB XeV2_2) ========================
const uint8_t MAT[9] = {1, 2, 4, 5, 6, 7, 8, 9, 10};   // S1 (ben PHAI) .. S9 (ben TRAI)
const uint8_t PWM_L = 14, L_IN1 = 12, L_IN2 = 13;       // TB6612 kenh A = motor TRAI
const uint8_t PWM_R = 15, R_IN1 = 17, R_IN2 = 16;       // TB6612 kenh B = motor PHAI
const uint8_t STBY = 11;
const uint8_t NUT_START = 19, NUT_CAL = 20;             // nut nhan xuong GND
const uint8_t DEN_CAL = 42, DEN_CHAY = 47;

// ======================== THONG SO CAN CHINH ========================
float KP = 0.06;          // ti le
float KI = 0.0;           // tich phan (thuong de 0)
float KD = 1.5;           // dao ham
int TOC_DO = 120;         // toc do co ban (0..255)
int PWM_MAX = 255;
const bool DAO_TRAI = false;   // motor quay nguoc thi doi true
const bool DAO_PHAI = false;
const bool LINE_DEN = true;    // line DEN tren nen TRANG (mat thu doc cao khi gap mau den)
const uint32_t CHU_KY_US = 2000;   // vong PID 2 ms

// ======================== BIEN ========================
const int N = 9;
int minV[N], maxV[N];     // ket qua CAL
int giaTri[N];            // da chuan hoa 0..1000 (1000 = line)
float viTri = 0, loiTruoc = 0, tichPhan = 0;
bool dangChay = false;

// ======================== MOTOR ========================
void motor(uint8_t pwm, uint8_t in1, uint8_t in2, int v, bool dao) {
  if (dao) v = -v;
  v = constrain(v, -PWM_MAX, PWM_MAX);
  digitalWrite(in1, v >= 0);
  digitalWrite(in2, v < 0);
  ledcWrite(pwm, abs(v));
}
void chay(int trai, int phai) {
  motor(PWM_L, L_IN1, L_IN2, trai, DAO_TRAI);
  motor(PWM_R, R_IN1, R_IN2, phai, DAO_PHAI);
}

// ======================== MAT ========================
void docMat() {
  for (int i = 0; i < N; i++) {
    int r = analogRead(MAT[i]);
    int d = maxV[i] - minV[i];
    int v = d > 50 ? (long)(r - minV[i]) * 1000 / d : 0;
    v = constrain(v, 0, 1000);
    giaTri[i] = LINE_DEN ? v : 1000 - v;
  }
}

// vi tri line: trung binh co trong so, S1 (phai) = -4000 ... S9 (trai) = +4000
float tinhViTri() {
  long tong = 0, tongW = 0;
  for (int i = 0; i < N; i++) {
    long w = (long)(i - (N - 1) / 2) * 1000;
    tong += w * giaTri[i];
    tongW += giaTri[i];
  }
  if (tongW < 300) return viTri > 0 ? 4000 : -4000;   // mat line: nho phia cuoi cung
  return (float)tong / tongW;
}

void calib() {
  for (int i = 0; i < N; i++) { minV[i] = 4095; maxV[i] = 0; }
  digitalWrite(DEN_CAL, HIGH);
  uint32_t t0 = millis();
  while (millis() - t0 < 3000) {
    for (int i = 0; i < N; i++) {
      int r = analogRead(MAT[i]);
      minV[i] = min(minV[i], r);
      maxV[i] = max(maxV[i], r);
    }
  }
  digitalWrite(DEN_CAL, LOW);
  Serial.println("CAL xong (min/max):");
  for (int i = 0; i < N; i++) Serial.printf("S%d %d/%d  ", i + 1, minV[i], maxV[i]);
  Serial.println();
}

bool bam(uint8_t pin) {   // bam va nha
  if (digitalRead(pin) == HIGH) return false;
  delay(20);
  while (digitalRead(pin) == LOW) {}
  delay(20);
  return true;
}

// ======================== SETUP / LOOP ========================
void setup() {
  Serial.begin(115200);
  pinMode(NUT_START, INPUT_PULLUP);
  pinMode(NUT_CAL, INPUT_PULLUP);
  pinMode(DEN_CAL, OUTPUT);
  pinMode(DEN_CHAY, OUTPUT);
  for (uint8_t p : {L_IN1, L_IN2, R_IN1, R_IN2, STBY}) pinMode(p, OUTPUT);
  ledcAttach(PWM_L, 20000, 8);
  ledcAttach(PWM_R, 20000, 8);
  digitalWrite(STBY, HIGH);
  analogReadResolution(12);
  for (int i = 0; i < N; i++) { analogSetPinAttenuation(MAT[i], ADC_11db); minV[i] = 0; maxV[i] = 4095; }
  chay(0, 0);
}

void loop() {
  if (!dangChay) {
    if (bam(NUT_CAL)) calib();
    if (bam(NUT_START)) { dangChay = true; loiTruoc = 0; tichPhan = 0; digitalWrite(DEN_CHAY, HIGH); }
    static uint32_t tIn = 0;
    if (millis() - tIn > 200) {   // in gia tri de quan sat
      tIn = millis();
      docMat();
      viTri = tinhViTri();
      for (int i = 0; i < N; i++) Serial.printf("%4d ", giaTri[i]);
      Serial.printf("| vi tri %6.0f\n", viTri);
    }
    return;
  }
  if (bam(NUT_START)) { dangChay = false; chay(0, 0); digitalWrite(DEN_CHAY, LOW); return; }

  static uint32_t tTruoc = 0;
  if (micros() - tTruoc < CHU_KY_US) return;
  tTruoc = micros();

  docMat();
  viTri = tinhViTri();
  float loi = viTri;                    // muon line o giua (vi tri 0)
  tichPhan = constrain(tichPhan + loi, -100000, 100000);
  float u = KP * loi + KI * tichPhan + KD * (loi - loiTruoc);
  loiTruoc = loi;
  // line lech phai (loi < 0) -> u < 0 -> banh trai nhanh hon -> xe re phai
  chay(TOC_DO - u, TOC_DO + u);
}
