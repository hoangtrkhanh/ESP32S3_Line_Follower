// Copyright (c) 2026 Hoang Trong Khanh - https://github.com/hoangtrkhanh/ESP32S3_Line_Follower
// Giay phep: CC BY-NC-SA 4.0 (https://creativecommons.org/licenses/by-nc-sa/4.0/) - xem file LICENSE.
// Duoc hoc, sua va chia se, KHONG duoc dung vao muc dich thuong mai. Khi dung lai hoac sua doi,
// PHAI giu nguyen 3 dong tren (ten tac gia + link) va chia se ban sua voi cung giay phep.
//
// XeV3 - board mat ARC16 (16 mat qua 1 mux CD74HC4067) + 4 x BTS7960 (board GA25_72) - PID do line co ban (ESP32-S3)
// Chi co: doc 14 mat tren cung -> CAL -> tinh vi tri line -> PID -> 2 motor.
// (2 mat X1/X2 phia truoc van doc va in ra Serial nhung khong dung trong PID)
//
// Cach dung:
//   1. Bam OK: CAL 3 giay, ke tay dua xe qua lai tren line cho moi mat thay ca trang va den.
//   2. Bam START: xe chay. Bam START lan nua: xe dung.
//   3. Mo Serial Monitor 115200 de xem gia tri mat va vi tri line.

// ======================== CHAN (GA25_72 + ARC16) ========================
const uint8_t MUX_SIG = 1;                       // ngo ra analog cua mux
const uint8_t MUX_SEL[4] = {42, 41, 40, 39};     // SEL0..SEL3
const uint8_t DEN_IR = 48;                       // HIGH = bat LED hong ngoai
// kenh mux cua tung mat: S1 (dau PHAI cung) .. S14 (dau TRAI cung), X1, X2
const uint8_t KENH[16] = {14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 15, 0};
const uint8_t IN_LA = 17, IN_LB = 16;            // motor TRAI: 2 nua cau BTS7960
const uint8_t IN_RA = 8, IN_RB = 9;              // motor PHAI
const uint8_t M_EN = 18;                         // bat ca 4 nua cau
const uint8_t NUT_START = 20, NUT_OK = 7;        // nut nhan xuong GND

// ======================== THONG SO CAN CHINH ========================
float KP = 0.05;          // ti le
float KI = 0.0;           // tich phan (thuong de 0)
float KD = 1.5;           // dao ham
int TOC_DO = 110;         // toc do co ban (0..255)
int PWM_MAX = 255;
const bool DAO_TRAI = false;   // motor quay nguoc thi doi true
const bool DAO_PHAI = false;
const bool LINE_DEN = true;    // line DEN tren nen TRANG (mat thu doc cao khi gap mau den)
const uint32_t CHU_KY_US = 2000;   // vong PID 2 ms

// ======================== BIEN ========================
const int N = 16;         // so mat doc
const int NA = 14;        // so mat tren cung dung cho PID (S1..S14)
int minV[N], maxV[N];     // ket qua CAL
int giaTri[N];            // da chuan hoa 0..1000 (1000 = line)
float viTri = 0, loiTruoc = 0, tichPhan = 0;
bool dangChay = false;

// ======================== MOTOR ========================
// BTS7960: quay toi = PWM vao chan A, chan B = 0; quay lui thi nguoc lai
void motor(uint8_t a, uint8_t b, int v, bool dao) {
  if (dao) v = -v;
  v = constrain(v, -PWM_MAX, PWM_MAX);
  ledcWrite(a, v > 0 ? v : 0);
  ledcWrite(b, v < 0 ? -v : 0);
}
void chay(int trai, int phai) {
  motor(IN_LA, IN_LB, trai, DAO_TRAI);
  motor(IN_RA, IN_RB, phai, DAO_PHAI);
}

// ======================== MAT ========================
int docKenh(uint8_t ch) {
  for (int b = 0; b < 4; b++) digitalWrite(MUX_SEL[b], (ch >> b) & 1);
  delayMicroseconds(3);   // cho mux on dinh
  return analogRead(MUX_SIG);
}

void docMat() {
  for (int i = 0; i < N; i++) {
    int r = docKenh(KENH[i]);
    int d = maxV[i] - minV[i];
    int v = d > 50 ? (long)(r - minV[i]) * 1000 / d : 0;
    v = constrain(v, 0, 1000);
    giaTri[i] = LINE_DEN ? v : 1000 - v;
  }
}

// vi tri line: trung binh co trong so, S1 (phai) = -6500 ... S14 (trai) = +6500
float tinhViTri() {
  float tong = 0, tongW = 0;
  for (int i = 0; i < NA; i++) {
    float w = (i - (NA - 1) / 2.0f) * 1000;
    tong += w * giaTri[i];
    tongW += giaTri[i];
  }
  if (tongW < 300) return viTri > 0 ? 6500 : -6500;   // mat line: nho phia cuoi cung
  return tong / tongW;
}

void calib() {
  for (int i = 0; i < N; i++) { minV[i] = 4095; maxV[i] = 0; }
  Serial.println("CAL 3 giay...");
  uint32_t t0 = millis();
  while (millis() - t0 < 3000) {
    for (int i = 0; i < N; i++) {
      int r = docKenh(KENH[i]);
      minV[i] = min(minV[i], r);
      maxV[i] = max(maxV[i], r);
    }
  }
  Serial.println("CAL xong (min/max):");
  for (int i = 0; i < N; i++) Serial.printf("%d/%d  ", minV[i], maxV[i]);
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
  pinMode(M_EN, OUTPUT);
  digitalWrite(M_EN, LOW);
  pinMode(NUT_START, INPUT_PULLUP);
  pinMode(NUT_OK, INPUT_PULLUP);
  for (uint8_t p : {IN_LA, IN_LB, IN_RA, IN_RB}) { ledcAttach(p, 20000, 8); ledcWrite(p, 0); }
  for (uint8_t p : MUX_SEL) pinMode(p, OUTPUT);
  pinMode(DEN_IR, OUTPUT);
  digitalWrite(DEN_IR, HIGH);
  analogReadResolution(12);
  analogSetPinAttenuation(MUX_SIG, ADC_11db);
  for (int i = 0; i < N; i++) { minV[i] = 0; maxV[i] = 4095; }
}

void loop() {
  if (!dangChay) {
    if (bam(NUT_OK)) calib();
    if (bam(NUT_START)) { dangChay = true; loiTruoc = 0; tichPhan = 0; digitalWrite(M_EN, HIGH); }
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
  if (bam(NUT_START)) { dangChay = false; chay(0, 0); digitalWrite(M_EN, LOW); return; }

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
