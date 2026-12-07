# XeV3 — xe dò line 16 mắt (BTS7960)

Bản nâng cấp của XeV2: 2 mạch tự thiết kế trên KiCad — **mạch chính GA25_72** (72 × 69,5 mm, 2 lớp) cắm board ESP32-S3 DevKit, và **mạch mắt ARC16** (16 cặp hồng ngoại xếp vòng cung, đọc qua bộ dồn kênh CD74HC4067). Động cơ dùng N20 hoặc GA25-370 có encoder, cầu H BTS7960, pin LiPo 3S.

## Linh kiện sử dụng

| Linh kiện | Số lượng | Công dụng |
|---|---:|---|
| ESP32-S3-DevKitC-1 N16R8 | 1 | Bộ điều khiển, cắm lên 2 hàng socket 1×22 |
| PCB mạch chính GA25_72 | 1 | Nguồn, driver, kết nối các module |
| PCB mạch mắt ARC16 v4 | 1 | 16 cặp mắt hồng ngoại + mux |
| BTS7960B (TO-263-7) | 4 | 2 cầu H (mỗi động cơ 2 con) |
| Mạch hạ áp MP1584EN | 1 | Tạo nguồn 5 V từ pin 3S |
| MPU-6050 (GY-521) | 1 | Gyro giữ hướng |
| VL53L0X (GY-530) | 1 | Đo vật cản phía trước, cắm qua JST PH 5 chân |
| OLED 0,96" SSD1306 I²C | 1 | Menu và hiển thị trạng thái |
| Tụ hóa 330 µF 25 V 8×10 | 2 | Lọc nguồn động cơ |
| Cầu chì PTC 2,5 A 1812 | 2 | Bảo vệ mỗi nhánh động cơ |
| Jack XT30U-M + công tắc MTS-102 | 1 + 1 | Cắm pin và bật/tắt nguồn |
| Nút bấm 6×6 | 6 | UP, OK, DOWN, LEFT, RIGHT, START |
| Domino KF301 2P | 2 | Ra động cơ trái/phải |
| IR333-A + PT334-6B | 16 + 16 | Phát / thu hồng ngoại của mạch mắt |
| CD74HC4067 + AO3400A | 1 + 1 | Dồn 16 kênh về 1 chân ADC; MOSFET bật/tắt LED phát |
| Động cơ N20 12 V 1000 rpm có encoder **hoặc** GA25-370 1360 rpm có encoder | 2 | Dẫn động |
| Bánh xe 48 × 30 mm (N20) | 2 | Bản GA25 dùng bánh sẵn có của người dùng |
| Pin LiPo 3S | 1 | Nguồn chính |
| Ốc mũ M3 | 1 | Điểm đỡ trượt phía trước |


## Các chân và cổng sử dụng (mạch chính GA25_72)

### Động cơ (BTS7960)

| Tín hiệu | GPIO | Ghi chú |
|---|---:|---|
| IN_LA / IN_LB | 17 / 16 | PWM động cơ trái (2 nửa cầu) |
| IN_RA / IN_RB | 8 / 9 | PWM động cơ phải |
| M_EN | 18 | Bật cả 4 BTS7960 (chân INH) |

### Encoder

| Tín hiệu | GPIO |
|---|---:|
| ENC_LA / ENC_LB | 4 / 5 |
| ENC_RA / ENC_RB | 14 / 13 |

### Mạch mắt ARC16

| Tín hiệu | GPIO | Ghi chú |
|---|---:|---|
| SIG | 1 | Ngõ ra analog của CD74HC4067 (ADC1) |
| SEL0 / SEL1 / SEL2 / SEL3 | 42 / 41 / 40 / 39 | Chọn kênh mux |
| LED_EN | 48 | Bật LED phát qua AO3400A |

### I²C, ToF, pin

| Tín hiệu | GPIO | Kết nối |
|---|---:|---|
| SDA1 / SCL1 | 2 / 15 | MPU-6050 |
| SDA2 / SCL2 | 21 / 47 | OLED + VL53L0X |
| XSHUT | 19 | Tắt/bật VL53L0X |
| VBAT_ADC | 10 | Đo áp pin qua cầu chia 100k / 22k |

### Nút bấm và chân dự phòng

| Nút | GPIO |
|---|---:|
| UP / OK / DOWN | 6 / 7 / 38 |
| LEFT / RIGHT / START | 12 / 11 / 20 |

Header dự phòng 2×4: GND, 3V3, IO0, IO3, IO45, IO46, TX, RX.

**GPIO19/20 trùng USB native nên phải nạp code qua cổng USB "UART" của DevKit.**

### Dây nối giữa các mạch

| Cáp | Thứ tự chân |
|---|---|
| Mạch chính ↔ mạch mắt (JST PH 10P, chân 1 nối chân 1) | SIG, S0, S1, 5V, EN, G, 5V, S3, S2, 3V3 |
| VL53L0X (JST PH 5P) | 3V3, G, SCL, SDA, XSH |
| Encoder (JST PH 4P, mỗi bên) | 3V3, G, A, B |
| Động cơ | Domino KF301 ML / MR |

## Mạch PCB

Bộ Gerber của mạch chính GA25_72 và mạch mắt ARC16 v4: [thư mục PCB](PCB/README.md).

> **Chú ý khi lắp:** chân MP1584 và cực jack XT30 trên mạch chính bị ngược. Lắp theo đúng chiều trong ảnh mạch chính bên dưới — xem thêm [lưu ý khi lắp](PCB/README.md#lưu-ý-khi-lắp-mạch-chính-ga25_72).

| Mạch chính — mặt trên (nút, MPU-6050, buck) | Mạch chính — mặt dưới (4 × BTS7960) |
|---|---|
| <img src="Media/Images/XeV3_MainBoard_Front.jpg" alt="Mạch chính GA25_72 mặt trên" width="380"> | <img src="Media/Images/XeV3_MainBoard_Back.jpg" alt="Mạch chính GA25_72 mặt dưới" width="380"> |

| Mạch mắt ARC16 — mặt LED (hướng xuống sàn) | Mạch mắt ARC16 — mặt linh kiện (mux CD74HC4067) |
|---|---|
| <img src="Media/Images/XeV3_SensorBoard_Front.jpg" alt="Mạch mắt ARC16 mặt LED" width="320"> | <img src="Media/Images/XeV3_SensorBoard_Back.jpg" alt="Mạch mắt ARC16 mặt linh kiện" width="320"> |

## Video chạy thử

- [Video chạy thử 01](Media/Videos/XeV3_Test_Run_01.mp4)

## Code

Chương trình PID dò line cơ bản: [XeV3_LineFollower_PID](Code/XeV3_LineFollower_PID/XeV3_LineFollower_PID.ino) (Arduino, board ESP32S3 Dev Module, core ESP32 3.x).

Code chỉ có: hiệu chuẩn 16 mắt qua mux, tính vị trí line, PID và điều khiển 2 động cơ qua BTS7960. Không dùng encoder, MPU, ToF hay OLED — để người học tự thêm. Chỉnh `KP`, `KD`, `TOC_DO` ở đầu file.

## File in 3D

| Bản N20 — [XeV3_Frame_N20_STL.zip](3D/XeV3_Frame_N20_STL.zip) | Bản GA25 — [XeV3_Frame_GA25_STL.zip](3D/XeV3_Frame_GA25_STL.zip) |
|---|---|
| <img src="3D/Images/XeV3_Frame_N20_Preview.png" width="400"> | <img src="3D/Images/XeV3_Frame_GA25_Preview.png" width="400"> |

Kẹp chỉ ôm thân motor (không kẹp hộp số), có gân ép để không lỏng. Bản GA25 không kèm bánh xe.

## Giấy phép

Thuộc giấy phép [CC BY-NC-SA 4.0](../LICENSE) của dự án, tác giả **Hoang Trong Khanh**. Xem điều kiện đầy đủ ở [README chính](../README.md#giấy-phép).

[← Về README chính](../README.md)
