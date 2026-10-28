# Xe dò line ESP32-S3

Xe dò line sử dụng ESP32-S3, mạch PCB riêng, dãy 9 mắt hồng ngoại và bộ điều khiển PID. Cảm biến VL53L0X hỗ trợ phát hiện vật cản phía trước; MPU6050 cung cấp dữ liệu chuyển động để hỗ trợ điều khiển hướng và tìm lại line.

<img src="media/images/robot-front.jpg" alt="Xe dò line ESP32-S3 — góc nhìn phía trước" width="440">

## Giới thiệu

Phần điều khiển được thiết kế cho các chức năng:

- Đọc 9 mắt hồng ngoại để xác định vị trí vạch và điều chỉnh hai động cơ bằng PID.
- Xử lý cua, giao lộ và lựa chọn nhánh trái/phải.
- Phát hiện vật cản bằng VL53L0X, thực hiện thao tác né và tìm lại line.
- Sử dụng gyro của MPU6050 để hỗ trợ giữ hướng và kiểm soát góc quay tương đối.
- Hiệu chuẩn cảm biến, chỉnh thông số và theo dõi trạng thái qua giao diện Wi-Fi trên xe.

Các chức năng trên mô tả thiết kế hiện tại. Video ở phần bên dưới ghi lại một lượt chạy thực tế trên đường line băng keo đen; chưa kèm số đo vận tốc hoặc thông số PID của lượt quay.

## Linh kiện sử dụng

| Linh kiện / cụm linh kiện | Số lượng | Công dụng |
|---|---:|---|
| Board phát triển ESP32-S3 | 1 | Đọc cảm biến, xử lý điều khiển và cung cấp giao diện Wi-Fi |
| PCB riêng cho xe | 1 | Kết nối board điều khiển, khối nguồn, driver và dãy cảm biến |
| Dãy cảm biến hồng ngoại analog 9 mắt | 1 dãy / 9 mắt | Phân biệt vạch và nền, xác định vị trí line |
| Driver động cơ hai kênh, giao tiếp kiểu TB6612FNG | 1 | Điều khiển chiều quay và PWM cho hai động cơ |
| Động cơ DC giảm tốc N20, không encoder | 2 | Dẫn động bánh trái và bánh phải |
| Bánh xe chủ động | 2 | Truyền chuyển động từ động cơ xuống mặt đường |
| Bánh tự do / cụm đỡ phía trước | 1 | Đỡ và cân bằng thân xe |
| Cảm biến khoảng cách ToF VL53L0X | 1 | Phát hiện vật cản phía trước |
| Module MPU6050 | 1 | Đọc gia tốc và tốc độ góc; hỗ trợ điều khiển hướng |
| Pin 18650 và khay nối tiếp 2 cell | 2 cell / 1 khay | Cấp nguồn cho xe |
| Module hạ áp LM2596 | 1 | Tạo nhánh nguồn 6 V theo cấu hình nguồn hiện có |
| Mạch hạ áp MP1584 | 1 | Tạo nhánh 5 V trên mạch theo tài liệu phần cứng |
| Nút START và CAL | 2 | Thao tác bắt đầu và hiệu chuẩn |
| LED CAL và READY | 2 | Báo trạng thái hiệu chuẩn và sẵn sàng |
| Khung xe, gá động cơ, dây và đầu nối | 1 bộ | Lắp ráp và kết nối các khối |

Danh sách được đối chiếu với ảnh xe và cấu hình phần cứng hiện có. Mã driver và khối nguồn được ghi theo tài liệu/cấu hình; ảnh hiện tại chưa đủ rõ để đọc toàn bộ nhãn linh kiện. Mã mắt thu/phát IR và bảng kê linh kiện thụ động sẽ được bổ sung cùng thiết kế PCB.

## Các chân và cổng sử dụng

Các số dưới đây là **GPIO của ESP32-S3**, không phải số thứ tự chân trên giắc hoặc socket. Bảng được đối chiếu từ cấu hình chân của dự án hiện tại.

### Cảm biến dò line

| Mắt cảm biến | GPIO ESP32-S3 | Kiểu tín hiệu |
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

Theo cấu hình phần cứng hiện có: khay 2 pin 18650 nối tiếp cấp vào LM2596; đầu ra dự kiến 6 V cấp nhánh VM/nguồn vào mạch, MP1584 tạo nhánh 5 V trên mạch. ESP32-S3, driver và cảm biến cần chung GND. Các mức 6 V/5 V ở đây là cấu hình thiết kế, chưa phải số đo dưới tải.

## Hình ảnh xe

Ảnh phía trước ở đầu trang cho thấy dãy cảm biến và các module gắn trên xe. Các ảnh bên dưới thể hiện bố trí tổng thể, PCB và mặt dưới khung xe.

| Toàn cảnh xe với board ESP32-S3 | PCB và các module khi tháo board ESP32-S3 |
|---|---|
| <img src="media/images/robot-top.jpg" alt="Toàn cảnh xe với board ESP32-S3" width="360"> | <img src="media/images/robot-pcb.jpg" alt="PCB, khối nguồn và driver động cơ" width="360"> |

Mặt dưới khung xe và cụm đỡ phía trước:

<img src="media/images/robot-underbody.jpg" alt="Mặt dưới khung xe dò line" width="560">

## Video chạy thử

[**Xem / tải video chạy thử**](media/videos/vid_test.mp4)

Video dài khoảng **16 giây**, độ phân giải **720 × 1280**, ghi lại xe di chuyển trên map line băng keo đen có các đoạn cong và nhiều nhánh.

Đoạn quay minh họa lượt chạy thực tế; các bài thử riêng về né vật cản và bắt lại line sẽ được bổ sung khi có tư liệu tương ứng.

## Mạch PCB

**Sẽ đăng sau.** File thiết kế, sơ đồ nguyên lý, bản vẽ PCB và Gerber sẽ được bổ sung tại thư mục [pcb](pcb/README.md).

## Code

**Sẽ đăng sau.** Mã nguồn, hướng dẫn biên dịch và hướng dẫn nạp sẽ được bổ sung tại thư mục [code](code/README.md).
