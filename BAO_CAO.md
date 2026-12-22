# Maison Library · D2 — Yêu cầu và bài toán

**DASA230179 · Quản lý mượn trả tài liệu · Nhóm hai thành viên được duyệt**

Một thủ thư quản lý các bản sách vật lý trên một máy. Mỗi bản có mã riêng, kể cả khi trùng tên. Khi phục vụ tại quầy, thủ thư cần xác định đúng bản, ai đang giữ và ai được nhận kế tiếp. Khi cân nhắc bổ sung tài liệu, thủ thư muốn thấy những bản có nhiều người chờ nhất.

## Phạm vi và ràng buộc

Mã sách và mã thẻ là số nguyên dương đến 2.147.483.647. Mã sách duy nhất trong kho. Năm từ 1 đến 9999. Tên và tác giả phải có nội dung, không chứa dấu chấm phẩy, nháy kép hay xuống dòng. Một bản chỉ có một người mượn tại một thời điểm. Không xóa bản đang cho mượn hoặc có người chờ. Thủ thư có thể sửa thông tin và năm, mã giữ nguyên.

| Mã | Tác vụ, đầu vào | Kết quả và trường hợp biên | Lý do |
|---|---|---|---|
| MC1 | Nhập chính xác mã bản tại Mượn & trả | Trả một bản với trạng thái hiện tại hoặc báo không có. Mã 10 không khớp 101. | Tránh giao nhầm khi nhiều bản cùng tên. |
| MC2 | Nhập khoảng năm đóng [a,b] tại Kho tài liệu | Tăng theo năm rồi mã. Cho phép a=b. Khoảng rỗng trả 0 dòng, đảo cận báo lỗi. | Lập danh sách rà soát theo đợt xuất bản, cần đủ mọi bản trong khoảng. |
| YC1 | Mượn, đặt chỗ, hủy chờ hoặc trả bằng cặp mã bản và thẻ | Cấm mượn kép, tự đặt cho bản mình đang giữ, chờ trùng hoặc trả sai thẻ. Trả đúng chuyển ngay cho thẻ đăng ký sớm nhất còn chờ. Nếu hàng trống thì bản có sẵn. | Người đăng ký trước không mất lượt khi có người hủy. |
| YC2 | Mở Tổng quan sau các giao dịch | Tối đa 5 bản từng được mượn hoặc đang có người chờ. Nhiều người chờ trước, sau đó nhiều lượt mượn, sau cùng mã nhỏ. Không có giao dịch thì hiện trạng thái trống. | Chỉ ra nhu cầu chưa được đáp ứng để cân nhắc mua thêm. Xếp hạng từng bản, chưa gộp các bản cùng tên. |

YC1 điều phối quyền nhận sách. YC2 kết hợp hai đại lượng thay đổi theo giao dịch. Khác với danh sách năm của MC2, báo cáo không nhận cận năm và chỉ lấy tối đa năm ứng viên. Một lượt chuyển tự động ghi hai sự kiện trả và mượn, tăng lượt mượn đúng một lần. Hủy chờ không làm giảm số lượt đã mượn.

**Giả định thiết kế.** Thủ thư tra mã thường xuyên, cập nhật danh mục ít hơn và chấp nhận tính lại thứ hạng khi tải bảng tổng quan. Đây là giả định nghiệp vụ cần nhóm xác nhận. Giao diện cũng tự tải lại tổng quan sau một số thao tác. Lịch sử 5 giao dịch, 16 lượt xem trong phiên và tìm chuỗi là tiện ích hỗ trợ. Dữ liệu cục bộ, không có phân quyền, tiền phạt hay nhiều người ghi đồng thời.

[Thiết kế](THIET_KE.md) · [Kiểm thử](KIEM_THU.md) · [Bàn giao](BAN_GIAO.md) · [Đề chính thức](https://challenge.kmin.edu.vn/#ch00/group-project-requirement-final-v2)
