# CO3009 – Hệ thống đèn giao thông hai tuyến

Bài tập lớn môn Vi xử lý – Vi điều khiển trên mạch XNUCLEO-F103RB (STM32F103RB).

## Chức năng theo đề bài

- Điều khiển hai tuyến đèn ở chế độ tự động, bằng tay và chỉnh thời gian.
- Đọc nhiệt độ, độ ẩm từ DHT20 và hiển thị trên LCD I2C.
- Lập lịch task định kỳ và one-shot, với SCH_Update chạy trong O(1).

## Khởi tạo firmware

Dự kiến đặt project STM32CubeIDE tại `firmware/traffic_light`. Chọn NUCLEO-F103RB trong Board Selector và đặt SYS → Debug → Serial Wire. Mốc đầu tiên là build project và thử nháy LED PA5 trên mạch.
