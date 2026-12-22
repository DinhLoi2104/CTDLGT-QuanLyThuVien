# D5 · Kiểm thử và bằng chứng hiệu năng

## Kết quả

Chạy KiemTra.bat hoặc bin/KiemTra.exe. Cả [lần 1](../kiemtra/lan1.txt), [lần 2](../kiemtra/lan2.txt) và [lần 3](../kiemtra/lan3.txt) đều đạt 42/42. Chạy thêm python kiemtra/api.py sau khi biên dịch bin/MaisonWeb.exe. [Sáu nhóm kiểm tra API](../kiemtra/api.txt) đều đạt trên dữ liệu tạm.

| Phạm vi | Bằng chứng |
|---|---|
| MC1 | Test 1–5, 8, 23–24, 39, 41 kiểm tra rỗng, va chạm, xóa giữa chuỗi, mở rộng và đối chiếu mã có/không tồn tại. |
| MC2 | 6–7, 15, 24, 40, 42 kiểm tra cận, cùng năm, cập nhật, thứ tự. API kiểm tra đảo cận và phân trang. |
| YC1 | 9–14, 16–18, 30 và kiểm tra trả sai, hủy giữa hàng, chuyển lượt, khởi động lại qua API. |
| YC2 | 25–30 kiểm tra rỗng, giới hạn, hòa, ưu tiên, thay đổi sau hủy và chuyển. |
| Hỗ trợ | 19–22, 31–38 kiểm tra lịch sử, tải file cũ, dữ liệu lỗi, lọc và sắp xếp. API mô phỏng lỗi ghi bằng cách chặn đường dẫn file tạm. |

## Số liệu thực nghiệm trên Windows x64

AMD Ryzen 5 5600H, Zig 0.13.0 C++17 -O2, đồng hồ steady_clock. Mỗi lần chạy tạo dữ liệu trong RAM với mt19937 hạt giống 42, mã 1…n và năm 1900…2024. Mỗi cột là trung vị của ba tổng thời gian, tính bằng ms. MC1 thử 2.000 mã trong 1…2n. MC2 thử 300 khoảng gồm hai năm liên tiếp. Đối chiếu chính xác toàn bộ kết quả với quét tuần tự, gồm thứ tự. Dữ liệu thử không ghi vào kho.

| Bản ghi | MC1 tra mã | Quét mã | MC2 tìm biên và duyệt | Quét khoảng |
|---:|---:|---:|---:|---:|
| 10.000 | 0,0209 | 14,4496 | 0,8299 | 4,7643 |
| 100.000 | 0,0497 | 366,5800 | 6,0492 | 105,1690 |

Ở 100.000 bản, 300 truy vấn khoảng nhanh hơn khoảng 17,4 lần so với quét. Khi n tăng 10 lần, số kết quả trung bình của mỗi khoảng cũng tăng gần 10 lần vì miền năm giữ nguyên. Do đó thời gian MC2 tăng dù tìm biên chỉ mất O(log n). MC1 có lợi thế do mã nguyên liên tiếp phân bố thuận lợi. Không suy rộng con số này cho trường hợp va chạm cực đoan. Thời gian rất nhỏ nhạy với bộ nhớ đệm và tải máy. Các phép đo loại trừ giao diện, mạng và ghi CSV.

Web đo riêng 200 mã và 100 khoảng, có cách sinh dữ liệu khác, kiểm tra hai kết quả trước khi trả. Mỗi lần yêu cầu chạy lại phép đo. Hai quy mô mặc định cách nhau 10 lần theo đề. Chưa có bằng chứng xác nhận riêng của giảng viên về quy mô.

## Nhật ký xử lý lỗi và kiểm chứng AI

Đây là ghi nhận kỹ thuật từ phiên làm việc với Codex. Mỗi thành viên cần ghi kiểm chứng cá nhân thực tế.

| Hiện tượng và nguyên nhân | Điều chỉnh | Kiểm chứng |
|---|---|---|
| KiemTra.bat cũ không tìm thấy trình biên dịch do dò đường dẫn VS cố định. Clang hiểu bind thành std::bind. | Tìm Zig cục bộ, g++ hoặc MSVC. Gọi ::bind. | Biên dịch ba chương trình, chạy bộ test và API. |
| Đặc tả cũ ghi 16 lượt. Thử 17 lượt trước khi sửa vẫn trả 17 vì 16 chỉ là sức chứa ban đầu. | Giữ 16 lượt mới nhất, loại mã bị xóa để không trỏ nhầm khi tái dùng mã. | Test 33–35 và thử qua API với 18 bản. |
| Sự kiện CSV cũ chỉ có 7 cột dưới tiêu đề 8 cột. | Ghi đủ 8 cột, tiếp tục nhận dòng sự kiện cũ. | Test 36–38 và khởi động lại. |
| Bấm đo lại vẫn nhận chuỗi JSON lưu lần đầu. | Bỏ biến tĩnh lưu kết quả. | Kiểm tra mã benchmarkData và hai lượt gọi API. |
| Khi ghi lỗi, bộ nhớ trước đây giữ thay đổi dù API báo thất bại. | Nạp lại file đã lưu khi ghi thất bại. | Chặn tạo file tạm, thử mượn, kiểm tra HTTP 500 và trạng thái chưa mượn. |

**Ca AI-audit đề xuất cho nhóm.** Codex đề xuất dùng Heap cho Top 5. Giả định dễ sai là mỗi lần mở báo cáo chỉ tốn chi phí lấy năm phần tử. Đọc đường gọi dashboard → top5 → dung cho thấy trước đó còn duyệt kho và dựng Heap. Phiên bản đầu thêm từng bản, có thể O(n log n). Bản sửa vun từ dưới lên, O(n), sau đó lấy tối đa năm phần tử. Kiểm tra tự động 25–30 xác nhận kết quả; chưa đo riêng tốc độ Heap. Nhóm cần tự chạy, đối chiếu và ghi nhận điều đã xác nhận hoặc sửa trước khi ký nhận.
