# Code

Hai chương trình PID dò line cơ bản cho ESP32-S3, dùng để học. Mỗi chương trình chỉ có các bước: đọc mắt → hiệu chuẩn (CAL) → tính vị trí line → PID → điều khiển 2 động cơ. Không có xử lý ngã rẽ hay vật cản, để người học tự phát triển thêm.

| Thư mục | Phần cứng |
|---|---|
| [XeV2_9Mat_TB6612_PID](XeV2_9Mat_TB6612_PID/XeV2_9Mat_TB6612_PID.ino) | 9 mắt analog + driver TB6612FNG (PCB XeV2 trong repo này) |
| [XeV3_16Mat_BTS7960_PID](XeV3_16Mat_BTS7960_PID/XeV3_16Mat_BTS7960_PID.ino) | 16 mắt qua mux CD74HC4067 + 4 nửa cầu BTS7960 |

## Cách dùng
1. Mở file `.ino` bằng Arduino IDE, chọn board **ESP32S3 Dev Module** (gói esp32 bản 3.x), nạp qua cổng USB-UART.
2. Bấm **CAL** (bản 16 mắt: nút **OK**), trong 3 giây kê tay đưa xe qua lại trên line.
3. Bấm **START** để chạy, bấm lần nữa để dừng.
4. Lúc xe đứng yên, Serial Monitor 115200 in giá trị từng mắt và vị trí line.

Thông số cần chỉnh nằm ở đầu mỗi file: `KP`, `KI`, `KD`, `TOC_DO`, `DAO_TRAI` / `DAO_PHAI` (đảo chiều motor), `LINE_DEN` (line đen trên nền trắng).

## Giấy phép
Code thuộc giấy phép [CC BY-NC-SA 4.0](../LICENSE). Không được xoá dòng bản quyền ở đầu mỗi file. Xem mục **Giấy phép** trong [README chính](../README.md).

[Quay lại giới thiệu dự án](../README.md)
