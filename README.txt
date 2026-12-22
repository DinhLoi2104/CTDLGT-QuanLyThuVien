MAISON LIBRARY | C++17 | Windows x64

1. Thử nhanh
Giải nén toàn bộ thư mục. Nhấn Demo.bat. Bản đóng gói có sẵn MaisonWeb.exe.
Mở http://127.0.0.1:8766 nếu trình duyệt không tự mở. Giữ cửa sổ lệnh.
Mỗi lần chạy dùng bản sao mới của mau.csv trong %TEMP%. Dừng phiên demo cũ
bằng Ctrl+C trước khi mở lại. Bản demo không ghi vào sach.csv của dự án.

2. Sử dụng thật
Dừng các phiên trước trên cổng 8765. Chỉ chạy một chương trình ghi sach.csv.
ChayWeb.bat biên dịch lại và mở http://127.0.0.1:8765.
Chay.bat biên dịch console cho nghiệp vụ cơ bản. Bản Web có thêm Top 5.
Có thể chạy MaisonWeb.exe từ thư mục đã giải nén rồi mở địa chỉ trên.
Sao lưu sach.csv trước khi thay đổi dữ liệu thật.

3. Biên dịch và kiểm thử
Giữ BienDich.bat trong thư mục gốc. Chọn một bộ C++17 có filesystem.
Hỗ trợ Zig, g++ hiện đại trên PATH hoặc MSVC với Windows SDK.
Để cài Zig bằng Python trên Windows, chạy trong CMD
python -m pip install --target "%LOCALAPPDATA%\Programs\MaisonLibrary" ziglang==0.13.0
Lần đầu biên dịch có thể mất vài phút. KiemTra.bat chạy 42 kiểm tra.
Có thể chạy KiemTra.exe trực tiếp nếu chưa thay mã nguồn.
Sau khi biên dịch Web, chạy python kiemtra/api.py để kiểm tra API trong thư mục tạm.
Dùng Python 3.9+ cho kiểm thử API. Web và console không cần Python để vận hành.

4. Hồ sơ
Xem BAO_CAO.md, THIET_KE.md, KIEM_THU.md, BAN_GIAO.md và CA_NHAN.md.
Dữ liệu mẫu có mã 101 đến 108. Mã thẻ là số nguyên dương.
