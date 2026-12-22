# API nội bộ Maison Library

Mặc định dùng `http://127.0.0.1:8765`.

| Method | Đường dẫn | Mục đích |
|---|---|---|
| GET | `/api/dashboard` | Thống kê tổng quan, giao dịch gần đây, danh sách được quan tâm |
| GET | `/api/books` | Danh sách có tìm kiếm, lọc năm, trạng thái, sắp xếp và phân trang |
| GET | `/api/book?id=101` | Tra cứu chính xác theo mã |
| POST | `/api/book` | Thêm tài liệu: `id`, `title`, `author`, `year` |
| PUT | `/api/book` | Sửa tài liệu: `id`, `title`, `author`, `year` |
| DELETE | `/api/book?id=101` | Xóa bản tài liệu không đang mượn và không có người chờ |
| POST | `/api/borrow` | Mượn: `id`, `card` |
| POST | `/api/return` | Trả: `id`, `card`; tự chuyển cho người đầu hàng nếu có |
| POST | `/api/waitlist` | Đặt chỗ: `id`, `card` |
| DELETE | `/api/waitlist?id=101&card=2026` | Hủy một lượt chờ |
| GET | `/api/priority` | Hàng chờ được xếp bằng Max-Heap |
| POST | `/api/view` | Đưa mã tài liệu vào Stack lịch sử xem |
| GET | `/api/recent` | Tối đa 16 lượt gần nhất, mới trước |
| POST | `/api/recent/pop` | Lấy mã ở đỉnh Stack |
| GET | `/api/benchmark` | Đo MC1 và MC2 ở 10.000 và 100.000 bản ghi |

Các API nhận dữ liệu biểu mẫu dạng `application/x-www-form-urlencoded` và trả JSON UTF-8. Không cần cài thư viện web hoặc JSON bên ngoài.

Demo dùng cổng 8766. GET /api/books nhận q, from, to, status (available, borrowed, waiting), sort (year, title, loans), page từ 1 và limit từ 5 đến 100. Tìm chuỗi con phân biệt dấu, chỉ đổi hoa thường ASCII. GET /api/book?id=... là tra cứu chính xác MC1. Khoảng năm đảo cận trả HTTP 400, mã không tìm thấy trả 404. Khi thay đổi phải kiểm tra cả trường ok của phản hồi. Lỗi ghi trả 500.
