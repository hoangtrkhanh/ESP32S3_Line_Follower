# Mạch PCB XeV3

Thiết kế trên KiCad, 2 lớp. Cả 2 mạch có chữ ký và dòng chữ "Design by Hoang Trong Khanh" ở lớp in chữ mặt dưới.

| Mạch | Gerber + file khoan |
|---|---|
| Mạch chính GA25_72 (72 × 69,5 mm) | [MainBoard_Gerber.zip](MainBoard_Gerber.zip) |
| Mạch mắt ARC16 v4 | [SensorBoard_ARC16_Gerber.zip](SensorBoard_ARC16_Gerber.zip) |

## Lưu ý khi lắp mạch chính GA25_72

> **Chân mạch hạ áp MP1584 và cực jack pin XT30 trên PCB bị ngược.** Khi hàn, lắp 2 linh kiện này **theo đúng chiều trong ảnh mạch thật** bên dưới, không theo ký hiệu in trên mạch. Đo kiểm tra cực nguồn bằng đồng hồ trước khi cắm pin.

<img src="../Media/Images/XeV3_MainBoard_Front.jpg" alt="Mạch chính GA25_72 đã lắp: chiều đúng của MP1584 và jack pin" width="420">

Điện trở **R_INH phải là 220 Ω**.

Theo [giấy phép](../../LICENSE), khi đặt làm mạch hoặc sửa thiết kế phải giữ nguyên chữ ký và tên tác giả trên lớp in chữ.

[← Về README XeV3](../README.md)
