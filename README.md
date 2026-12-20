# CO3009 – Hệ thống đèn giao thông hai tuyến

Bài tập lớn môn Vi xử lý – Vi điều khiển trên mạch XNUCLEO-F103RB (STM32F103RB).

## Chức năng theo đề bài

- Điều khiển hai tuyến đèn ở chế độ tự động, bằng tay và chỉnh thời gian.
- Đọc nhiệt độ, độ ẩm từ DHT20 và hiển thị trên LCD I2C.
- Lập lịch task định kỳ và one-shot, với SCH_Update chạy trong O(1).

## Build và vận hành

Import `firmware/traffic_light` bằng File → Open Projects from File System trong STM32CubeIDE 1.7.0. Nếu đã mở project, chọn project rồi nhấn F5 để IDE nhận các file mới. Ctrl+B để build cấu hình Debug. Kết nối ST-LINK và chọn Run As → STM32 C/C++ Application để nạp. Bốn nút dùng pull-up nội, nhấn mức 0 và thả mức 1 theo cấu hình lab. Nút đang giữ lúc khởi động cần được thả trước lần nhấn đầu tiên.

| Chế độ | Nút 1 (D7) | Nút 2 (D8) | Nút 3 (D9) | Nút 4 (D10) |
|---|---|---|---|---|
| Tự động | Sang bằng tay, tuyến 1 đỏ và tuyến 2 xanh | — | — | — |
| Bằng tay | Sang chỉnh giờ, hai tuyến đỏ | Sang pha tiếp theo | Sang pha tiếp theo | Sang pha tiếp theo |
| Chỉnh giờ | Lưu và về tự động nếu hợp lệ | Chọn đỏ, xanh, vàng | Tăng 1 giây | Giảm 1 giây |

Khi chỉnh, đèn tuyến 1 hiển thị màu đang chọn (đỏ → xanh → vàng), tuyến 2 giữ đỏ. Mỗi giá trị nằm trong 1–99 giây. Ví dụ, muốn xanh 4 giây và vàng 2 giây, đặt đỏ 6 giây. Khi đỏ khác tổng xanh và vàng, LCD hiện `Need R=G+Y` và cho sửa tiếp. Giá trị lưu trong RAM cho tới lần reset.

```mermaid
stateDiagram-v2
    [*] --> KhoiDong
    KhoiDong --> TuDong: hai đỏ 0,5 giây
    TuDong --> BangTay: nút 1, dừng timer pha
    BangTay --> BangTay: nút 2, 3 hoặc 4, sang pha kế
    BangTay --> ChinhGio: nút 1, hai đỏ
    ChinhGio --> ChinhGio: chọn và sửa hoặc lưu sai
    ChinhGio --> TuDong: nút 1, lưu hợp lệ và bắt đầu pha 0
```

Cả hai chế độ chạy đèn dùng cùng chuỗi pha (tuyến 1 / tuyến 2). Ở tự động, hết thời gian thì sang pha kế. Ở bằng tay, hệ thống đợi một lần nhấn nút 2, 3 hoặc 4 để sang pha kế.

| Pha | Tuyến 1 | Tuyến 2 | Thời gian mặc định |
|---|---|---|---|
| 0 | Đỏ | Xanh | 3 s |
| 1 | Đỏ | Vàng | 2 s |
| 2 | Xanh | Đỏ | 3 s |
| 3 | Vàng | Đỏ | 2 s, sau đó quay lại pha 0 |

## Tổ chức mã

Các file ứng dụng nằm trong `Core/Src`, khai báo trong `Core/Inc`. TIM2 gọi `SCH_Update` mỗi 10 ms. Scheduler dùng mảng task với delay tương đối. Ngắt chỉ cập nhật phần tử đầu, còn vòng lặp chính dispatch task đã đến hạn. Delay và period của scheduler tính bằng tick. Software timer của FSM nhận thời lượng bằng ms.

| Task | Lịch | Công việc |
|---|---|---|
| start_controller | One-shot sau 500 ms | Khởi tạo bộ chống dội, bật tự động và đăng ký task điều khiển |
| control_run | 10 ms | Software timer, chống dội và chạy một trong ba FSM |
| dht20_run | 100 ms | Tách lệnh đo và đọc sang hai lượt, bắt đầu phép đo mới mỗi 5 giây khi cảm biến hoạt động bình thường |
| lcd_run | 20 ms | Khởi tạo LCD, cập nhật dòng thay đổi |

Hai module đèn dùng D3–D4 và D5–D6. Theo quan sát của nhóm trên cả hai tuyến, 00 tắt, 01 vàng, 10 xanh, 11 đỏ. DHT20 và LCD dùng I2C1 tại PB8/PB9. Driver LCD giả định màn 16×2 HD44780 qua PCF8574, thử các địa chỉ 7-bit 0x21, 0x27 và 0x3F. Khi chưa nhận mẫu cảm biến hợp lệ, LCD hiển thị `DHT20: --`.

## Nguồn và trạng thái

Cấu trúc FSM và API scheduler theo thông báo BTL CO3009. Scheduler và software timer được điều chỉnh từ Core.zip của nhóm. Công cụ AI hỗ trợ tích hợp firmware, driver I2C và tài liệu. Giao thức đo theo [datasheet DHT20](https://www.kyohritsu.com/eclib/PDF/d/dht20.pdf).

Đã build Debug cho STM32F103RB. Phần đã quan sát trên mạch gồm LED PA5 và bảng màu hai tuyến. Ba chế độ, bốn nút, DHT20 và LCD trong bản tích hợp đang chờ chạy trên bộ kit thực tế.

## Đối chiếu báo cáo CO3009 với phần đã hiện thực

| Mục trong mẫu | Nội dung cần trình bày và minh chứng |
|---|---|
| 1. Giới thiệu | Ảnh hệ thống thật, bảng chức năng và sơ đồ khối từ GPIO/I2C/TIM2 qua driver, scheduler đến FSM. |
| 2. Thiết kế | Lập bảng nút theo chế độ. Ở mục 2.3, giải thích từng lần chuyển AUTO → MANUAL → TUNING → AUTO: cặp đèn, timer, task, biến đếm, nội dung LCD và điều kiện không cho hai tuyến cùng xanh. Khi lưu sai, hệ thống ở lại TUNING. |
| 3. Hiện thực | Đối chiếu chân trên schematic với file .ioc. Trình bày bốn API scheduler, task one-shot và vì sao SCH_Update chỉ xử lý đầu mảng nên đạt O(1). Mô tả chống dội, software timer, DHT20 (chu kỳ 5 s), LCD; vẽ sơ đồ và bảng chuyển trạng thái chi tiết cho từng FSM, dẫn tới các hàm tương ứng. |
| 4. Tổng kết | Ghi riêng các mục đã build, đã thử trên PC và đã demo trên kit. Bổ sung kết quả chuyển chế độ lúc đèn vàng, nhấn liên tục, từ chối thời gian sai và hiển thị mẫu DHT20 thật. Phân công và tỉ lệ đóng góp phải khớp trang bìa và lịch sử Git. |
| 5. Hướng dẫn sử dụng | Trình bày cây thư mục thực tế, cách import, build, nạp, trạng thái sau reset và thao tác bốn nút. Cuối báo cáo ghi nguồn schematic và datasheet đã dùng. |

Theo thông báo, trọng số dự kiến cho FSM và chuyển chế độ là 30%, chức năng đèn 20%, báo cáo và demo 20%, scheduler 10%, module phụ trợ 10%, tổ chức mã nguồn 10%. Khi chốt bản nộp, điền lớp, mã nhóm, thành viên, link GitHub, nhánh/tag và commit trên bìa; cập nhật mục lục, xóa hướng dẫn màu xám, xuất PDF theo tên `CO3009_Nhom<XX>_Report.pdf`. Ảnh kit, kết quả đo và tỉ lệ đóng góp cần do nhóm xác nhận.
