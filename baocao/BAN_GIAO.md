# D8–D9 · Kịch bản và kiểm tra bàn giao

## Demo nhóm trong 3 phút

Chạy Demo.bat từ bản giải nén. Mỗi lần bắt đầu có 8 bản trống giao dịch. Dữ liệu thử được cách ly với kho thật. Trước buổi trình bày, chạy KiemTra.bat và giữ cửa sổ kết quả để trình bày hiệu năng.

| Thời gian | Thao tác | Kết quả cần chỉ ra |
|---|---|---|
| 0–25 giây | Mượn & trả → Tra cứu nhanh → 101 | Dế Mèn phiêu lưu ký. Mỗi mã đại diện cho đúng một bản vật lý. |
| 25–50 giây | Kho tài liệu → từ 2020 đến 2020, sắp năm | 101 trước 104, cả hai cùng năm. |
| 50–100 giây | Mượn 101 cho thẻ 1, mượn 104 cho thẻ 2. Đặt chờ 104 cho 3 rồi 4. Mở Hàng chờ. | 3 đứng trước 4. Nếu còn thời gian, thử đăng ký trùng thẻ 3. |
| 100–130 giây | Trả 104 bằng thẻ 2. Tra cứu lại 104 và mở Tổng quan. | 3 đang giữ, 4 còn chờ. Lão Hạc xếp đầu với 1 chờ, 2 lượt mượn. Mã 101 đứng sau. |
| 130–180 giây | Chuyển sang cửa sổ kết quả KiemTra.bat | Đọc hai mốc, số truy vấn và đơn vị. So cùng cặp phương pháp, nêu ảnh hưởng của số kết quả. |

Chuỗi thao tác chính đã được chạy qua API trên bản demo. Cần tập trực tiếp để kiểm tra thời gian thực tế. Dừng bằng Ctrl+C trước khi chạy phiên demo mới.

## Bảo vệ cá nhân và câu hỏi nhóm

Mỗi thành viên có khoảng 2,5 phút. Chuẩn bị truy vết đoạn mình thực sự viết, giải thích một lựa chọn, chỉ ra giả định làm thay đổi lựa chọn, mô tả phần đồng đội và đối chiếu nhật ký AI. Dành thêm 2 phút cho câu hỏi chung về xung đột, phương án bị loại hoặc đổi yêu cầu. Theo đề, khi bảo vệ cá nhân chỉ dùng tài liệu đã nộp, không có AI hoặc đồng đội hỗ trợ.

## Danh mục đối chiếu trước khi nộp

| Mốc theo lịch học | Minh chứng | Tình trạng trong gói |
|---|---|---|
| Ngày 5 | D1 của từng người, D2 chung | D2 ở BAO_CAO.md. Cần lấy D1 gốc và đối chiếu D2 đã nộp. |
| Ngày 7 và 12 | D4, D5, hai quy mô | Mã nguồn, dữ liệu mẫu, hướng dẫn, bộ test và log. Xác nhận quy mô với thầy. |
| Ngày 13 | D3 | THIET_KE.md là bản chung. Cần phần biện minh cá nhân có tên và nguồn đóng góp. |
| Ngày 14–15 | D6, D7, D8, D9 | Có mẫu cá nhân, kịch bản và gói kỹ thuật. Cần hồ sơ thật, xác nhận AI-audit, đánh giá chéo bảo mật và bảo vệ trực tiếp. |

Lịch sử Git cục bộ bắt đầu tại thời điểm tiếp quản. File LICH_SU.txt và lich-su.bundle trong ZIP chỉ phản ánh những thay đổi được ghi từ đó. Dùng git clone lich-su.bundle ThuVien-LichSu để xem lại nguồn nếu cần. Bổ sung kho gốc và biên bản làm việc nếu nhóm có. Không nhập điểm đánh giá chéo bảo mật vào ZIP chung.
