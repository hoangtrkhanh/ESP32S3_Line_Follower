# Xe dò line ESP32-S3

Dự án xe dò line dùng ESP32-S3, mạch PCB tự thiết kế, điều khiển PID. Repo gồm **2 phiên bản**, mỗi bản có thư mục riêng chứa đủ sơ đồ chân, linh kiện, PCB, code và file in 3D.

| | [XeV2 — 9 mắt](XeV2_9Mat/README.md) | [XeV3 — 16 mắt](XeV3_16Mat/README.md) |
|---|---|---|
| Mắt dò line | 9 cặp, đọc thẳng 9 chân ADC | 16 cặp xếp vòng cung, qua mux CD74HC4067 |
| Driver động cơ | TB6612FNG | 4 × BTS7960B |
| Động cơ | N20 không encoder | N20 hoặc GA25-370 có encoder |
| Pin | 2S | LiPo 3S |
| PCB | EasyEDA, 1 mạch | KiCad, mạch chính GA25_72 + mạch mắt ARC16 |
| Cảm biến thêm | VL53L0X, MPU6050 | VL53L0X, MPU-6050, OLED, 6 nút |
| Code mẫu | [XeV2_LineFollower_PID](XeV2_9Mat/Code/XeV2_LineFollower_PID/XeV2_LineFollower_PID.ino) | [XeV3_LineFollower_PID](XeV3_16Mat/Code/XeV3_LineFollower_PID/XeV3_LineFollower_PID.ino) |
| File in 3D | [XeV2_N20](XeV2_9Mat/3D/XeV2_Frame_N20_STL.zip) | [XeV3_N20](XeV3_16Mat/3D/XeV3_Frame_N20_STL.zip), [XeV3_GA25](XeV3_16Mat/3D/XeV3_Frame_GA25_STL.zip) |

<img src="XeV2_9Mat/Media/Images/XeV2_Front.jpg" alt="Xe dò line XeV2" width="440">

## Cấu trúc thư mục

```
XeV2_9mat/     pcb/  code/  3d/  media/   (bản 9 mắt + TB6612)
XeV3_16mat/    pcb/  code/  3d/           (bản 16 mắt + BTS7960)
LICENSE        CC BY-NC-SA 4.0
```

Code mẫu là PID dò line cơ bản, không xử lý gì thêm — để người học tự phát triển.

## Giấy phép

Toàn bộ dự án (PCB, code, file in 3D, hình ảnh, video) thuộc giấy phép **[Creative Commons BY-NC-SA 4.0](LICENSE)**, tác giả **Hoang Trong Khanh**.

- **Được phép:** học, sao chép, sửa đổi, chia sẻ lại.
- **Không được phép:** dùng vào mục đích thương mại (bán mạch, bán khung in, bán xe, bán bộ kit, bán khóa học hay dịch vụ có dùng thiết kế hoặc code này) khi chưa có sự đồng ý bằng văn bản của tác giả.
- **Bắt buộc khi dùng lại hoặc sửa đổi:**
  - Ghi tên tác giả **Hoang Trong Khanh** và link tới repo này.
  - **Code:** giữ nguyên dòng bản quyền ở đầu mỗi file.
  - **File in 3D:** ghi tên tác giả khi chia sẻ lại file gốc hoặc bản sửa.
  - **PCB:** giữ nguyên chữ ký tác giả (và dòng "Design by Hoang Trong Khanh" trên mạch XeV3) ở lớp in chữ khi đặt làm mạch.
  - Bản sửa đổi phải chia sẻ với cùng giấy phép CC BY-NC-SA 4.0.

Liên hệ tác giả qua GitHub nếu muốn dùng cho mục đích thương mại.
