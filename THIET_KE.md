# D3 · Thiết kế và biện minh lựa chọn

Căn cứ [bốn yêu cầu D2](BAO_CAO.md) và Chương 16. Báo cáo này tái phân tích phần mềm đã được bàn giao, có hỗ trợ của Codex. Phần lập luận riêng của từng người cần được chính người đó bổ sung.

## 1. Câu hỏi quyết định trước khi chọn

| Yêu cầu | Q1 · Thứ tự | Q2 · Khóa và thao tác chính | Q3 · Chịu được trường hợp xấu nhất? | Q4 · Điều kiện thực tế |
|---|---|---|---|---|
| MC1 | Không cần thứ tự | Mã nguyên duy nhất, tra nhiều ở quầy | Có thể chịu một lần tra tuyến tính, không có hạn thời gian cứng | Chấp nhận giữ thêm chỉ mục trong RAM |
| MC2 | Tăng theo năm rồi mã | Rà soát theo năm, đọc nhiều hơn thay đổi danh mục | Chịu được dời n bản khi cập nhật, muốn đọc liên tiếp k kết quả | Ít thay đổi năm, ưu tiên cài đặt gọn |
| YC1 | Phục vụ người đăng ký sớm nhất | Hàng riêng từng mã, thêm cuối, lấy đầu, đôi lúc hủy giữa | Chấp nhận quét q thẻ để tìm trùng hoặc hủy | Giả định mỗi hàng ngắn, cần dễ kiểm tra thứ tự |
| YC2 | Chỉ cần tối đa năm vị trí đầu | Khóa gồm số chờ, lượt mượn, mã. Thay đổi khi giao dịch | Chấp nhận duyệt kho mỗi lần làm mới | Cùng lúc chỉ có một thủ thư. Tránh duy trì thêm trạng thái qua từng giao dịch |

## 2. Bảy tiêu chí của các phương án

Chi phí tiệm cận cho m phần tử, k kết quả. Cột vị trí là truy cập theo thứ hạng hoặc chỉ số của dãy, không phải vị trí vật lý bất kỳ. Khóa và so sánh có chi phí hằng số. Các cận truy vấn giả định đúng khóa sắp thứ tự.

| Phương án | Tìm khóa | Vị trí | Chèn / xóa | Duyệt có thứ tự | Khoảng / lân cận | Cực trị | Trung bình và xấu nhất |
|---|---|---|---|---|---|---|---|
| Mảng động chưa sắp | O(m) | O(1) | Cuối O(1) khấu hao, giữa O(m) | Sắp trước O(m log m) | Quét O(m), chưa sắp kết quả | O(m) | Nối cuối có thể O(m) khi cấp lại |
| Mảng đã sắp | O(log m) | O(1) | O(m) | O(m) | O(log m+k) | O(1) | Tìm biên luôn O(log m), dịch chuyển có thể O(m) |
| Bảng băm nối chuỗi | O(1) kỳ vọng | Không hỗ trợ | O(1) kỳ vọng khấu hao | Gom rồi sắp O(m log m) | Quét O(m) khi số ô cùng bậc m | O(m) | Va chạm xấu O(m), mở rộng O(m) |
| Cây tìm kiếm cân bằng | O(log m) | O(m) nếu không lưu kích thước cây con | O(log m) | O(m) | O(log m+k) | O(log m) | Đảm bảo O(log m) nếu giữ cân bằng |
| Deque theo lượt | O(m) | O(1) với std::deque | Hai đầu O(1), giữa O(m) | Theo lượt O(m) | Theo khóa cần quét O(m) | Hai đầu O(1), lớn nhất theo khóa O(m) | Dò trùng và hủy có thể O(m) |
| Max-Heap | O(m) với khóa tùy ý | Không có thứ hạng trực tiếp | Thêm hoặc lấy đỉnh O(log m) khi đủ chỗ | Rút hết O(m log m) | Quét O(m) | Xem lớn nhất O(1) | Vun xuống tối đa O(log m), dựng cả khối O(m) |

## 3. Quyết định và phương án bị loại

**MC1.** BangBam tự cài đặt dùng mã chia dư số ô, nối chuỗi bằng Sach::tiep. Ban đầu 17 ô. Khi đầy, số ô tăng thành 2m+1 và mọi khóa được phân phối lại. Duyệt đúng một chuỗi vì mọi mã cùng số dư nằm chung ô. So mã đầy đủ để phân biệt va chạm. Mảng theo năm không thể tìm nhị phân theo mã độc lập. Cây theo mã phù hợp hơn nếu cần bảo đảm cận xấu hoặc nguồn mã có phân bố bất lợi.

**MC2.** MangNam sở hữu các bản qua unique_ptr. Khi nạp, nối cuối rồi Merge Sort O(n log n), bộ nhớ phụ O(n). Khi thêm hoặc sửa, dịch con trỏ giữ thứ tự (năm, mã). dauNam duy trì đoạn [l,r) với mọi phần tử trước l có năm nhỏ hơn cận và từ r trở đi không nhỏ hơn cận. Khi l=r tìm được đầu đoạn, duyệt tới lúc vượt cận trên. Tổng O(log n+k), bộ nhớ kết quả O(k). Bảng băm theo năm không tự sắp theo mã. Nếu danh mục cập nhật dày, cân nhắc cây cân bằng theo cặp khóa để hạ chi phí cập nhật. Ghi toàn bộ CSV vẫn có chi phí riêng.

**YC1.** Dùng std::deque theo từng bản. Thêm cuối và lấy đầu O(1). Kiểm tra thẻ trùng và hủy bất kỳ O(q). Bỏ thẻ giữa không đổi thứ tự các thẻ còn lại. Một ngăn xếp sẽ phục vụ người mới trước. Nếu q lớn và hủy liên tục, cân nhắc danh sách đôi kèm chỉ mục thẻ. Không tính deque thư viện vào số cấu trúc tự viết.

**YC2.** HangUuTien tự cài đặt Max-Heap trên vùng chứa vector. Chỉ nhận sách có lượt mượn hoặc người chờ. Nút cha thắng hoặc hòa hai con theo cùng một bộ so sánh. Vun từ nút cha cuối về gốc đảm bảo hai cây con đã hợp lệ trước khi sửa cha. Rút gốc, thay bằng phần tử cuối và vun xuống. Dựng O(n) do đa số nút gần lá, rút tối đa 5 lần O(5 log n), bộ nhớ tạm O(n). Sắp toàn bộ theo mức quan tâm tốn O(n log n) dù chỉ cần năm bản. Nếu bộ nhớ chật, Heap giới hạn năm ứng viên sẽ tiết kiệm hơn. Nếu giao diện cần truy vấn liên tục, xem xét duy trì chỉ mục ưu tiên thay vì dựng lại.

## 4. Xung đột MC1 và YC2

Khi nhiều bản cùng tên, thủ thư phải tìm đúng bản theo mã. Lúc xét bổ sung sách, mã nhỏ nhất chưa chắc có nhiều người chờ. Bảng băm theo mã tra nhanh nhưng phải duyệt để biết bản đứng đầu. Heap cho cực đại ngay tại gốc nhưng có thể phải xem hết các nút khi tìm mã. Một cây chỉ sắp theo một trong hai khóa cũng không hỗ trợ hiệu quả cả hai cách truy cập độc lập.

Giữ bảng băm lâu dài, dựng Heap từ trạng thái hiện tại khi tạo báo cáo. Mỗi lần mượn hợp lệ tăng lượt. Đặt và hủy thay đổi số chờ. Khi trả có người đợi, giảm một người chờ và tăng một lượt. Yêu cầu kế tiếp nhìn thấy dữ liệu đã cập nhật vì máy chủ xử lý tuần tự và Heap chỉ sống trong lúc đọc. Đổi lại phải trả chi phí dựng mỗi lần tải tổng quan, kể cả sau thao tác tự làm mới. Hai chỉ mục mã và năm cùng tham chiếu một đối tượng. Sửa năm dời quyền sở hữu, địa chỉ đối tượng không đổi. Xóa phải tháo khỏi bảng băm trước khi giải phóng đối tượng.

## 5. Kiến trúc và chi phí toàn hệ thống

    Web HTML/JS → bộ chuyển HTTP trong server.cpp ┐
    Console main.cpp ────────────────────────────┴→ thuvien.h + truyvan.h
                                                           ↕
                                                    luutru.h ↔ CSV

| Tầng | Trách nhiệm |
|---|---|
| Presentation | Nhập, kiểm tra biểu mẫu, gọi API và hiển thị. server.cpp đọc HTTP, gọi lõi, phân trang, định dạng JSON và chạy phép đo minh họa. |
| DSA Core | thuvien.h thực hiện MC1, MC2 và YC1. truyvan.h thực hiện YC2, lọc, sắp xếp và lịch sử xem. |
| Persistence | luutru.h đọc vào đối tượng tạm rồi thay thế khi hợp lệ. Ghi ra file tạm trước khi đổi tên. Không giải quyết truy vấn nghiệp vụ. |

Hai cấu trúc trung tâm tự viết là BangBam và HangUuTien. Vector cung cấp bộ nhớ, thuật toán băm, nối chuỗi, mở rộng, so sánh và vun do chương trình thực hiện. Các phần hỗ trợ gồm lịch sử 16 lượt theo phiên, 5 giao dịch lưu bền và Merge Sort theo tên hoặc lượt. Lọc thêm điều kiện quét k kết quả một lần, sau đó sắp r kết quả còn lại nếu cần, O(r log r) phép so sánh. Tìm chuỗi phụ thuộc độ dài văn bản, không đồng nhất với MC1.

Với n bản và W thẻ đang chờ, lưu lại toàn bộ file tốn O(n+W) khi độ dài trường được chặn. MC1 trả kèm q thẻ qua Web còn cần O(q) để tạo JSON. Kết quả benchmark trong RAM không đại diện thời gian ghi ổ đĩa. Không mở hai tiến trình cùng sửa một kho. Nếu đọc lại thất bại sau lỗi ổ đĩa, dừng chương trình và kiểm tra bản sao trước khi thao tác tiếp.
