# Xe dò line ESP32-S3

Xe dò line sử dụng ESP32-S3, mạch PCB riêng, cụm cảm biến quang 18 phần tử và bộ điều khiển PID. VL53L0X hỗ trợ phát hiện vật cản phía trước; MPU6050 cung cấp dữ liệu chuyển động để hỗ trợ điều khiển hướng và tìm lại line.

<img src="media/images/robot-front.jpg" alt="Xe dò line ESP32-S3 — góc nhìn phía trước" width="440">

## Giới thiệu

Phần điều khiển được thiết kế cho các chức năng:

- Thu nhận tín hiệu từ 9 kênh cảm biến quang để xác định vị trí vạch và điều chỉnh tốc độ hai động cơ bằng PID.
- Điều khiển hướng di chuyển tại các đoạn cong và điểm giao cắt theo quy tắc chọn nhánh đã cấu hình.
- Phát hiện vật cản bằng VL53L0X, thực hiện thao tác né và tìm lại line.
- Sử dụng gyro của MPU6050 để hỗ trợ giữ hướng và kiểm soát góc quay tương đối.
- Hiệu chuẩn cảm biến, chỉnh thông số và theo dõi trạng thái qua giao diện Wi-Fi trên xe.

## Linh kiện sử dụng

| Linh kiện / cụm linh kiện | Số lượng | Công dụng |
|---|---:|---|
| Board phát triển ESP32-S3 | 1 | Đọc cảm biến, xử lý điều khiển và cung cấp giao diện Wi-Fi |
| PCB riêng cho xe | 1 | Kết nối board điều khiển, khối nguồn, driver và dãy cảm biến |
| LED đỏ | 9 | Hàng LED của cụm dò line |
| Phototransistor thu hồng ngoại PT334-6B | 9 | Hàng thu tín hiệu của cụm dò line |
| Điện trở 120 Ω | Theo PCB | Linh kiện thụ động trên PCB |
| Điện trở 10 kΩ | Theo PCB | Linh kiện thụ động trên PCB |
| Driver động cơ hai kênh, giao tiếp kiểu TB6612FNG | 1 | Điều khiển chiều quay và PWM cho hai động cơ |
| Động cơ DC giảm tốc N20, không encoder | 2 | Dẫn động bánh trái và bánh phải |
| Bánh xe chủ động | 2 | Truyền chuyển động từ động cơ xuống mặt đường |
| Bánh tự do / cụm đỡ phía trước | 1 | Đỡ và cân bằng thân xe |
| Cảm biến khoảng cách ToF VL53L0X | 1 | Phát hiện vật cản phía trước |
| Module MPU6050 | 1 | Đọc gia tốc và tốc độ góc; hỗ trợ điều khiển hướng |
| Pack pin 2S kết hợp mạch sạc | 1 bộ | Cấp nguồn trực tiếp vào VM và nạp lại pin |
| Mạch hạ áp MP1584 | 1 | Tạo nhánh nguồn 5 V trên PCB |
| Nút START và CAL | 2 | Thao tác bắt đầu và hiệu chuẩn |
| LED CAL và READY | 2 | Báo trạng thái hiệu chuẩn và sẵn sàng |
| Khung xe, gá động cơ, dây và đầu nối | 1 bộ | Lắp ráp và kết nối các khối |

Hai hàng của cụm dò line có tổng cộng 18 phần tử quang, gồm 9 LED đỏ và 9 PT334-6B. Tín hiệu thu được đọc qua 9 kênh analog S1–S9. Số lượng cụ thể của điện trở, tụ và đầu nối sẽ được bổ sung cùng thiết kế PCB.

## Các chân và cổng sử dụng

### Cảm biến dò line

| Kênh cảm biến | GPIO ESP32-S3 | Kiểu tín hiệu |
|---|---:|---|
| S1 | 1 | Analog / ADC1 |
| S2 | 2 | Analog / ADC1 |
| S3 | 4 | Analog / ADC1 |
| S4 | 5 | Analog / ADC1 |
| S5 | 6 | Analog / ADC1 |
| S6 | 7 | Analog / ADC1 |
| S7 | 8 | Analog / ADC1 |
| S8 | 9 | Analog / ADC1 |
| S9 | 10 | Analog / ADC1 |

Quy ước mặc định trong cấu hình: khi nhìn từ trên xuống và đầu xe hướng lên, S9 nằm bên trái, S1 nằm bên phải. Giữ đúng nhãn S1–S9 khi đối chiếu dây.

### Driver động cơ

| Tín hiệu driver | GPIO ESP32-S3 | Vai trò |
|---|---:|---|
| PWMA | 14 | PWM kênh A |
| AIN1 | 12 | Điều khiển chiều kênh A |
| AIN2 | 13 | Điều khiển chiều kênh A |
| PWMB | 15 | PWM kênh B |
| BIN1 | 17 | Điều khiển chiều kênh B |
| BIN2 | 16 | Điều khiển chiều kênh B |
| STBY | 11 | Cho phép / đưa driver về chế độ chờ |

Mặc định kênh A điều khiển bánh trái, kênh B điều khiển bánh phải. Cấu hình PWM là 20 kHz, độ phân giải 8 bit. Hai ngõ ra của mỗi kênh nối với động cơ tương ứng. Chiều quay thực tế phụ thuộc cách nối dây và cấu hình đảo chiều.

### Bus I²C dùng chung

| Tín hiệu | GPIO ESP32-S3 | Kết nối |
|---|---:|---|
| SDA | 40 | SDA của MPU6050 và VL53L0X |
| SCL | 41 | SCL của MPU6050 và VL53L0X |

| Thiết bị | Địa chỉ I²C 7 bit | Ghi chú |
|---|---|---|
| VL53L0X | `0x29` | Không gán GPIO cho XSHUT trong cấu hình hiện tại |
| MPU6050 | `0x68` hoặc `0x69` | Phụ thuộc trạng thái chân AD0; không gán GPIO cho INT |

Bus mặc định chạy ở 400 kHz. Hai module dùng chung SDA/SCL và GND. Mức tín hiệu SDA/SCL phía ESP32-S3 phải là 3,3 V; điện áp cấp VCC cần chọn theo đúng phiên bản module thực tế.

### Nút bấm và LED

| Tín hiệu | GPIO ESP32-S3 | Cách hoạt động |
|---|---:|---|
| START | 19 | Ngõ vào kéo lên nội; nhấn nối xuống GND |
| CAL | 20 | Ngõ vào kéo lên nội; nhấn nối xuống GND |
| LED CAL | 42 | Sáng khi mức HIGH |
| LED READY | 47 | Sáng khi mức HIGH |

### Cổng nạp và giao tiếp

| Cổng / giao tiếp | Sử dụng trong dự án |
|---|---|
| USB-UART trên board | Nạp chương trình và giao tiếp Serial; baud hiện tại 115200 |
| Wi-Fi | Kết nối giao diện cấu hình trên xe; địa chỉ mặc định `http://192.168.73.1` |
| I²C | Kết nối chung MPU6050 và VL53L0X qua GPIO40/41 |
| ADC | Đọc 9 tín hiệu analog của dãy cảm biến line |
| PWM và GPIO số | Điều khiển driver, nút bấm và LED |

**GPIO19/20 đang được dùng cho START/CAL và trùng với USB native D−/D+ của ESP32-S3. Cấu hình này sử dụng cổng USB-UART để nạp và giao tiếp, không dùng đồng thời USB native trên hai chân đó.**

### Các nhánh nguồn

Pack pin 2S kết hợp mạch sạc cấp nguồn trực tiếp vào chân **VM** của driver động cơ. Mạch MP1584 trên PCB tạo nhánh nguồn 5 V. ESP32-S3, driver và các cảm biến dùng chung GND.

## Hình ảnh xe

Ảnh phía trước ở đầu trang cho thấy dãy cảm biến và các module gắn trên xe. Các ảnh bên dưới thể hiện bố trí tổng thể, PCB và mặt dưới khung xe.

| Toàn cảnh xe với board ESP32-S3 | PCB và các module khi tháo board ESP32-S3 |
|---|---|
| <img src="media/images/robot-top-portrait.jpg" alt="Toàn cảnh xe với board ESP32-S3" width="360"> | <img src="media/images/robot-pcb.jpg" alt="PCB, khối nguồn và driver động cơ" width="360"> |

Mặt dưới khung xe và cụm đỡ phía trước:

<img src="media/images/robot-underbody.jpg" alt="Mặt dưới khung xe dò line" width="560">

## Video chạy thử

- [Video chạy thử 01](media/videos/vid_test.mp4)

## Mạch PCB

Thiết kế được thực hiện trên EasyEDA. Các tệp phần cứng đã công bố:

- [Sơ đồ nguyên lý XeV2 (PDF)](pcb/Schematic_XeV2_2026-11-04.pdf)
- [Bộ Gerber XeV2, gồm file khoan (ZIP)](pcb/Gerber_XeV2_PCB_XeV2_2_2026-11-04.zip)

Xem thông tin tệp và ghi chú đối chiếu linh kiện tại [thư mục PCB](pcb/README.md).

## Code

Hai chương trình PID dò line cơ bản (9 mắt + TB6612 và 16 mắt + BTS7960) nằm trong thư mục [code](code/README.md).

## File in 3D

Khung, gá motor và khay pin cho XeV2 (9 mắt) và XeV3 (16 mắt, motor N20 hoặc GA25) nằm trong thư mục [3d](3d/README.md), kèm ảnh xem trước từng chi tiết.

## Giấy phép

Toàn bộ dự án (PCB, code, file in 3D, hình ảnh, video) thuộc giấy phép **[Creative Commons BY-NC-SA 4.0](LICENSE)**, tác giả **Hoang Trong Khanh**.

- **Được phép:** học, sao chép, sửa đổi, chia sẻ lại.
- **Không được phép:** dùng vào mục đích thương mại (bán mạch, bán khung in, bán xe, bán bộ kit, bán khóa học hay dịch vụ có dùng thiết kế hoặc code này) khi chưa có sự đồng ý bằng văn bản của tác giả.
- **Bắt buộc khi dùng lại hoặc sửa đổi:**
  - Ghi tên tác giả **Hoang Trong Khanh** và link tới repo này.
  - **Code:** giữ nguyên dòng bản quyền ở đầu mỗi file.
  - **File in 3D:** ghi tên tác giả khi chia sẻ lại file gốc hoặc bản sửa.
  - **PCB:** giữ nguyên chữ ký và dòng chữ "Design by Hoang Trong Khanh" trên lớp in chữ của mạch khi đặt làm mạch.
  - Bản sửa đổi phải chia sẻ với cùng giấy phép CC BY-NC-SA 4.0.

Liên hệ tác giả qua GitHub nếu muốn dùng cho mục đích thương mại.
