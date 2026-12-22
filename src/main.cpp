#include "luutru.h"
#include <iostream>

string nhap(string goiY) {
    cout << goiY;
    string t;
    if (!getline(cin, t)) throw runtime_error("Đã kết thúc nhập.");
    return t;
}

int so(string goiY, int minVal = 1, int maxVal = 2147483647) {
    while (true) {
        int x = docSo(nhap(goiY));
        if (x >= minVal && x <= maxVal) return x;
        cout << "Nhập số nguyên từ " << minVal << " đến " << maxVal << ".\n";
    }
}

void hien(const Sach& s) {
    cout << s.ma << " | " << s.ten << " | " << s.tacGia << " | " << s.nam;
    if (s.nguoiMuon) cout << " | Đang mượn: " << s.nguoiMuon;
    else cout << " | Có sẵn";
    if (!s.cho.empty()) {
        cout << " | Chờ:";
        for (int x : s.cho) cout << ' ' << x;
    }
    cout << '\n';
}

bool xuLy(ThuVien& tv, int chon) {
    if (chon == 1 || chon == 6) {
        int tu = 1, den = 9999;
        if (chon == 6) {
            tu = so("Từ năm: ", 1, 9999);
            den = so("Đến năm: ", tu, 9999);
        }
        auto ds = tv.khoang(tu, den);
        cout << "Tìm thấy " << ds.size() << " tài liệu.\n";
        for (size_t i = 0; i < ds.size(); i++) {
            if (i && i % 15 == 0 && nhap("Enter xem tiếp, 0 dừng: ") == "0") break;
            hien(*ds[i]);
        }
        return false;
    }
    if (chon == 11) {
        if (tv.ganDay().empty()) cout << "Chưa có giao dịch.\n";
        for (const auto& t : tv.ganDay()) cout << t << '\n';
        return false;
    }
    int ma = so("Mã tài liệu: ");
    const Sach* s = tv.tim(ma);
    if (chon == 2 && s) {
        cout << "Mã đã tồn tại.\n";
        return false;
    }
    if (chon != 2 && !s) {
        cout << "Không tìm thấy mã này.\n";
        return false;
    }
    if (s) hien(*s);
    if (chon == 5) return false;
    if (chon == 2 || chon == 3) {
        string ten = nhap("Tên tài liệu: ");
        string tg = nhap("Tác giả: ");
        int nam = so("Năm xuất bản: ", 1, 9999);
        if (!hopLe(ten) || !hopLe(tg)) {
            cout << "Tên và tác giả phải có nội dung, không chứa dấu ; hoặc dấu nháy kép.\n";
            return false;
        }
        if (chon == 2) return tv.them(ma, ten, tg, nam);
        return tv.sua(ma, ten, tg, nam);
    }
    if (chon == 4) {
        if (s->nguoiMuon) cout << "Không thể xóa sách đang mượn.\n";
        else if (nhap("Nhập XOA để xác nhận: ") == "XOA") return tv.xoa(ma);
        return false;
    }
    int the = so("Mã thẻ bạn đọc: ");
    bool ok = false;
    if (chon == 7) {
        ok = tv.muon(ma, the);
        if (!ok) cout << "Đã có người mượn. Chọn 9 để xếp hàng.\n";
    }
    if (chon == 8) {
        ok = tv.tra(ma, the);
        if (!ok) cout << "Thẻ không khớp với người đang mượn.\n";
        else if (s->nguoiMuon) cout << "Đã chuyển sách cho thẻ " << s->nguoiMuon << ".\n";
    }
    if (chon == 9) {
        ok = tv.datCho(ma, the);
        if (!ok) cout << "Sách còn sẵn hoặc thẻ đã mượn hay đã đặt chỗ.\n";
    }
    if (chon == 10) {
        ok = tv.huyCho(ma, the);
        if (!ok) cout << "Không có thẻ này trong hàng chờ.\n";
    }
    if (ok) hien(*s);
    return ok;
}

int main() {
    // File BAT chạy từ thư mục gốc. Mở trực tiếp EXE từ bin cũng dùng cùng kho.
    if (!fs::is_directory("data") && fs::is_directory("../data") && fs::is_directory("../web"))
        fs::current_path("..");
    if (!fs::is_directory("data")) {
        cerr << "Khong tim thay thu muc data. Hay chay tu thu muc ThuVien.\n";
        return 1;
    }
    ThuVien tv;
    string file = "data/sach.csv";
    if (fs::exists(file) && !nap(tv, file)) {
        cerr << "Không đọc được data/sach.csv. Hãy kiểm tra định dạng. File được giữ nguyên.\n";
        return 1;
    }
    try {
        while (true) {
            cout << "\n=== THƯ VIỆN | " << tv.danhSach().size() << " tài liệu ===\n"
                 << " 1. Danh sách             2. Thêm tài liệu\n"
                 << " 3. Sửa tài liệu          4. Xóa tài liệu\n"
                 << " 5. Tìm theo mã           6. Lọc theo năm xuất bản\n"
                 << " 7. Mượn                  8. Trả và chuyển lượt\n"
                 << " 9. Đặt chỗ              10. Hủy đặt chỗ\n"
                 << "11. Năm giao dịch mới nhất\n 0. Thoát\n";
            int chon = so("Chọn: ", 0, 11);
            if (chon == 0) break;
            if (xuLy(tv, chon)) {
                if (!luu(tv, file)) {
                    cerr << "Không lưu được. Kiểm tra quyền ghi và đóng file CSV.\n";
                    return 1;
                }
                cout << "Đã lưu.\n";
            }
        }
    } catch (const runtime_error& e) {
        cout << e.what() << '\n';
    }
}
