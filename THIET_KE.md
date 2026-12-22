# Maison Library — Hệ thống quản lý thư viện và mượn trả tài liệu

## 1. Mục tiêu và phạm vi

Hệ thống quản lý từng bản tài liệu bằng mã duy nhất. Người dùng có thể tra cứu, lọc theo khoảng năm xuất bản, thêm/sửa/xóa, ghi nhận mượn trả, đặt chỗ và theo dõi giao dịch. Một mã đại diện cho một bản vật lý; nhiều bản cùng tên có thể được quản lý bằng các mã khác nhau.

Sản phẩm có giao diện Web chạy cục bộ, được phục vụ bởi chương trình C++17. Giao diện chỉ nhận dữ liệu và hiển thị; các thao tác tìm kiếm, sắp xếp, mượn trả và xếp hạng đều được xử lý trong C++.

## 2. Mô hình đầu vào, đầu ra và ràng buộc

| Nhu cầu | Đầu vào | Đầu ra | Ràng buộc chính |
|---|---|---|---|
| MC1 — tra cứu chính xác | Mã tài liệu | Một bản ghi hoặc thông báo không tồn tại | Mã nguyên dương, duy nhất |
| MC2 — truy xuất theo khoảng | Năm bắt đầu, năm kết thúc | Danh sách bản trong khoảng, tăng theo năm rồi mã | 1 ≤ năm bắt đầu ≤ năm kết thúc ≤ 9999 |
| Đặt chỗ | Mã tài liệu, mã thẻ | Vị trí cuối hàng chờ | Chỉ đặt khi bản đang được mượn; một thẻ không được đặt trùng |
| Giao dịch gần đây | Thao tác mượn/trả | Năm sự kiện mới nhất | Lưu sự kiện mới trước, giới hạn 5 sự kiện |
| Xếp hạng tài liệu | Số người chờ và lượt mượn | Danh sách ưu tiên | Ưu tiên số người chờ; nếu bằng nhau xét lượt mượn |
| Tra cứu vừa xem | Mã tài liệu vừa mở | Lịch sử xem theo LIFO | Lưu trong phiên chạy, tối đa 16 mã |

## 3. Kiến trúc ba tầng

| Tầng | Thành phần | Trách nhiệm |
|---|---|---|
| Presentation | `web/index.html`, HTML, CSS, JavaScript | Hiển thị dashboard, biểu mẫu, bảng, bộ lọc và biểu đồ; gửi yêu cầu tới API cục bộ |
| DSA Core | `thuvien.h`, `server.cpp` | Quản lý dữ liệu, Hash Table, Sorted Array, tìm kiếm, sắp xếp, Queue, Stack, Max-Heap |
| Persistence | `luutru.h`, `sach.csv` | Nạp dữ liệu lúc khởi động và ghi dữ liệu sau thay đổi |

Máy chủ chỉ lắng nghe tại `127.0.0.1:8765`. Giao diện và API chạy trên cùng máy; không cần Internet sau khi đã có bộ cài C++.

## 4. Lựa chọn cấu trúc dữ liệu và thuật toán

### 4.1 Hash Table cho MC1

- Khóa: mã tài liệu nguyên dương.
- Hàm băm: `ma % so_o`.
- Xử lý va chạm: separate chaining bằng con trỏ liên kết `Sach::tiep`.
- Khi số phần tử đạt số ô băm, bảng được mở rộng và băm lại.
- Trung bình kỳ vọng O(1) với phân bố khóa phù hợp; trường hợp xấu nhất O(n) khi nhiều khóa dồn vào một ô.
- So sánh phương án: quét tuyến tính O(n). Bảng băm dùng thêm bộ nhớ cho chỉ mục để giảm thời gian tra cứu thường xuyên.

### 4.2 Sorted Array cho MC2

- `MangNam` giữ các bản ghi theo `(nam, ma)` tăng dần.
- `dauNam` dùng tìm kiếm nhị phân để tìm vị trí đầu tiên có năm không nhỏ hơn năm bắt đầu.
- Sau đó duyệt đến khi năm vượt quá cận trên; chi phí O(log n + k), với k là số kết quả.
- Chèn và xóa cần dịch phần tử, trường hợp xấu nhất O(n).
- So sánh phương án: mảng chưa sắp xếp phải quét O(n), sau đó nếu cần thứ tự còn phải sắp xếp.

### 4.3 Queue cho hàng chờ

Mỗi bản tài liệu có hàng chờ theo FIFO. Người đến trước được đặt ở cuối hàng; khi trả sách, phần tử đầu hàng được chuyển thành người mượn. Hàng chờ đang sử dụng `deque<int>` của thư viện chuẩn; thao tác đầu/cuối O(1), tìm thẻ để hủy O(q), với q là số người trong hàng.

### 4.4 Stack cho lịch sử tra cứu

`NganXepMa` trong `server.cpp` tự quản lý vùng nhớ động, tăng gấp đôi sức chứa khi đầy. Mã vừa xem được đẩy lên đỉnh; thao tác lấy khỏi đỉnh tuân theo LIFO. Push/pop O(1) khấu hao.

### 4.5 Max-Heap cho danh sách ưu tiên

`HangUuTien` tự cài đặt heap nhị phân tối đa. Khóa ưu tiên là số người đang chờ; nếu bằng nhau, số lượt mượn lớn hơn được ưu tiên; nếu vẫn bằng nhau, mã nhỏ hơn đứng trước. Thêm/lấy phần tử O(log n), xem phần tử ưu tiên nhất O(1).

### 4.6 Merge Sort cho sắp xếp

Danh mục có thể sắp xếp theo tên hoặc lượt mượn bằng Merge Sort tự cài đặt trong `server.cpp`. Thời gian O(n log n), bộ nhớ phụ O(n). Chỉ mục năm đã được duy trì sẵn nên không cần sắp xếp lại khi truy xuất theo khoảng năm.

## 5. Biện minh theo Q1–Q4

| Yêu cầu | Q1 — thứ tự | Q2 — khóa và thao tác | Q3 — trường hợp xấu nhất | Q4 — đánh đổi |
|---|---|---|---|---|
| MC1 | Không cần thứ tự, cần một bản ghi đúng mã | Mã tài liệu | Hash Table có thể O(n) khi va chạm cực đoan | Chấp nhận bộ nhớ chỉ mục để tra trung bình O(1); nếu bắt buộc chặn xấu nhất, cân nhắc cấu trúc có thứ tự |
| MC2 | Năm tăng dần, cùng năm tăng theo mã | Khoảng năm, trả k kết quả | Tìm biên O(log n), duyệt O(k); cập nhật O(n) | Giữ mảng đã sắp xếp để truy xuất khoảng nhanh, chấp nhận chèn/xóa tốn O(n) |
| Hàng chờ | Đến trước phục vụ trước | Thêm cuối, lấy đầu, hủy theo thẻ | Hủy và dò trùng O(q) | Dùng deque để thao tác hai đầu thuận tiện; nếu hàng dài và hủy nhiều, cần thêm chỉ mục theo thẻ |
| Lịch sử xem | Mới nhất ở đỉnh | Push/pop | O(1) khấu hao | Stack phù hợp vì chỉ cần thao tác ở đỉnh; không tối ưu truy vấn ngẫu nhiên |
| Xếp hạng | Phần tử ưu tiên cao nhất trước | Số người chờ, sau đó lượt mượn | Push/pop O(log n) | Heap tránh sắp xếp toàn bộ khi chỉ cần lấy thứ tự ưu tiên |

## 6. Xung đột và đồng bộ chỉ mục

Tra cứu mã và truy xuất theo năm yêu cầu hai thứ tự khác nhau. `BangBam` giữ con trỏ đến đối tượng `Sach`; `MangNam` sở hữu đối tượng bằng `unique_ptr`. Việc dịch vị trí trong mảng không di chuyển đối tượng sách. Khi sửa năm, bản ghi được lấy khỏi mảng rồi chèn lại theo khóa mới. Khi xóa, phải tháo khỏi bảng băm và mảng trước khi giải phóng bộ nhớ.

Đây là quyết định đánh đổi: thêm bộ nhớ cho chỉ mục mã và duy trì đồng bộ hai cấu trúc để đáp ứng hai kiểu truy vấn khác nhau.

## 7. Persistence

Dữ liệu chính lưu trong `sach.csv`, gồm mã, tên, tác giả, năm, tổng lượt mượn, thẻ đang mượn và hàng chờ. Giao dịch gần đây cũng được ghi vào CSV. Định dạng cũ không có cột `luot_muon` vẫn được đọc; khi ghi lần kế tiếp, chương trình dùng định dạng mới.

Tầng Persistence chỉ đọc/ghi tệp. Tìm kiếm, lọc và sắp xếp được thực hiện trong DSA Core, không dùng câu lệnh truy vấn CSV để thay thế cấu trúc dữ liệu.

## 8. Bằng chứng kiểm thử và benchmark

`KiemTra.bat` chạy bộ kiểm thử gồm va chạm Hash Table, mã trùng, biên khoảng năm, sửa/xóa chỉ mục, sai thẻ trả, FIFO, hủy lượt chờ, lưu/nạp CSV, đếm lượt mượn và đối chiếu MC1/MC2 ở 10.000 và 100.000 bản ghi.

Trang Phòng thí nghiệm DSA tạo dữ liệu giả lập trong bộ nhớ và đo trên máy đang chạy chương trình:
- MC1: 200 truy vấn Hash Table so với 200 lần quét tuyến tính.
- MC2: 100 truy vấn khoảng dùng tìm biên nhị phân so với 100 lần quét toàn bộ.
- Hai phương án được đối chiếu kết quả trước khi thời gian được hiển thị.

Thời gian phụ thuộc máy, trình biên dịch và tải hệ thống. Một lần benchmark không tự chứng minh Big-O; cần kết hợp phân tích thuật toán và kết quả ở nhiều quy mô.

## 9. Phân công gợi ý cho nhóm hai người

| Thành viên | Phần chính | Minh chứng nên tự chuẩn bị |
|---|---|---|
| Thành viên 1 | Hash Table, tra cứu mã, mượn/trả, kiểm tra thẻ và xử lý va chạm | Giải thích hàm băm, chaining, mở rộng bảng; tự chạy test mã trùng và va chạm |
| Thành viên 2 | Sorted Array, tìm kiếm nhị phân theo năm, Merge Sort, benchmark MC2 | Giải thích biên trái, thứ tự `(năm, mã)`, chi phí chèn/xóa; tự chạy test khoảng |
| Cùng thực hiện | Queue, Stack, Max-Heap, giao diện, Persistence, tích hợp và bảo vệ | Nhật ký họp, commit, debug, peer review và AI-audit thực tế |

Tài liệu này là bản thiết kế hỗ trợ. Mỗi thành viên cần tự ghi nhận phần đã đọc, sửa, chạy thử và hiểu; không dùng tài liệu này để khẳng định đóng góp chưa thực hiện.
