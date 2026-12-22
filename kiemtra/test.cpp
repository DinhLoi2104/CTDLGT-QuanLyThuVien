#include "../src/luutru.h"
#include "../src/truyvan.h"
#include <iostream>
#include <chrono>
#include <random>
using namespace chrono;

int tong = 0;

void check(bool dung, string ten) {
    if (!dung) throw runtime_error(ten);
    cout << "PASS " << ++tong << "  " << ten << '\n';
}

void test() {
    ThuVien t;
    check(!t.tim(1) && t.khoang(1, 9999).empty(), "Thư viện rỗng");
    check(t.them(1,"A","An",2020) && t.them(18,"B","Bình",2019)
          && t.them(35,"C","Chi",2020), "Ba mã cùng ô băm");
    check(t.tim(1)->ten == "A" && t.tim(18)->ten == "B" && !t.tim(52), "Tìm qua va chạm");
    check(!t.them(1,"D","An",2000), "Từ chối mã trùng");
    check(!t.them(0,"A","B",1) && !t.them(2," ","B",2024) &&
          !t.them(2,"A;B","B",2024), "Chặn dữ liệu sai");
    auto a = t.khoang(2020,2020);
    check(a.size() == 2 && a[0]->ma == 1 && a[1]->ma == 35, "Cùng năm, tăng theo mã");
    check(t.khoang(2019,2020).size() == 3 && t.khoang(2021,2030).empty()
          && t.khoang(2020,2019).empty(), "Hai biên và khoảng rỗng");
    check(t.xoa(18) && !t.tim(18) && t.tim(1) && t.tim(35), "Xóa giữa chuỗi băm");
    check(!t.datCho(1,7) && !t.muon(0,7) && !t.tra(1,0), "Thao tác sai trạng thái");
    check(t.muon(1,7) && !t.muon(1,8) && !t.xoa(1) && t.tim(1)->luotMuon == 1, "Mượn, chặn mượn kép và đếm lượt");
    check(t.datCho(1,8) && t.datCho(1,9) && t.datCho(1,10), "Ba người chờ");
    check(!t.datCho(1,7) && !t.datCho(1,9), "Chặn đặt trùng");
    check(t.huyCho(1,9) && !t.huyCho(1,9), "Hủy giữa hàng");
    check(!t.tra(1,10) && t.tim(1)->nguoiMuon == 7, "Trả sai thẻ");
    check(t.sua(1,"Sách, tập 1","An",2024) && t.khoang(2020,2020).size() == 1
          && t.danhSach()[1].ma == 1, "Sửa năm và cập nhật vị trí");
    string file = (fs::temp_directory_path() / ("tv_test_" + to_string(steady_clock::now().time_since_epoch().count()) + ".csv")).string();
    ThuVien u;
    check(luu(t,file) && nap(u,file) && u.tim(1)->cho.size() == 2 &&
          u.tim(1)->ten == "Sách, tập 1" && u.tim(1)->luotMuon == 1 && u.ganDay() == t.ganDay(), "Ghi và đọc lại cả số lượt mượn");
    check(u.tra(1,7) && u.tim(1)->nguoiMuon == 8 && u.tra(1,8)
          && u.tim(1)->nguoiMuon == 10 && u.tim(1)->luotMuon == 3, "Chuyển đúng lượt và tăng bộ đếm mượn");
    check(u.tra(1,10) && !u.tim(1)->nguoiMuon && !u.tra(1,10), "Hết hàng chờ");
    check(u.ganDay().size() == 5 && u.ganDay().front().find("Trả") == 0, "Giữ 5 giao dịch mới nhất");
    check(luu(u,file) && nap(t,file) && t.ganDay() == u.ganDay(), "Ghi đè và khôi phục lịch sử");
    ofstream(file) << tieuDeCu << "\n501;Sach cu;Tac gia cu;2020;0;;\n";
    ThuVien legacy;
    check(nap(legacy,file) && legacy.tim(501) && legacy.tim(501)->luotMuon == 0, "Đọc tương thích CSV phiên bản cũ");
    ofstream(file) << tieuDeCu << "\n1;A;B;2020;0;;\n1;C;D;2021;0;;\n";
    check(!nap(t,file) && t.tim(35), "CSV lỗi không thay dữ liệu đang dùng");
    fs::remove(file);
    for (int i = 100; i < 1100; i++) t.them(i,"S","T",2000 + i % 20);
    bool dung = true;
    for (int i = 100; i < 1100; i++) if (!t.tim(i) || t.tim(i)->ma != i) dung = false;
    check(dung && t.tim(1) && t.tim(35), "Mở rộng bảng băm");
    check(t.xoa(1) && !t.tim(1) && t.khoang(2024,2024).empty(), "Xóa khỏi cả hai chỉ mục");
}

void testBoSung() {
    ThuVien t;
    for(int id=1;id<=7;id++) t.them(id,"Sach "+to_string(8-id),"A",2020);
    check(top5(t).empty(), "Chưa có lượt mượn thì Top 5 rỗng");
    for(int i=1;i<=6;i++) t.muon(i,100+i);
    auto a = top5(t);
    check(a.size()==5 && a[0]->ma==1 && a[4]->ma==5, "Top 5 giới hạn, hòa thì mã nhỏ trước");
    t.tra(6,106);
    t.muon(6,206);
    check(top5(t)[0]->ma==6,"Cùng số chờ, ưu tiên nhiều lượt mượn");
    t.datCho(4,200);
    check(top5(t)[0]->ma==4,"Ưu tiên số chờ trước lượt mượn");
    t.huyCho(4,200);
    check(top5(t)[0]->ma==6,"Cập nhật thứ hạng sau hủy");
    t.datCho(2,201);
    t.tra(2,102);
    check(t.tim(2)->nguoiMuon==201 && top5(t)[0]->ma==2,"Chuyển lượt và tính lại hạng");
    check(locSach(t,1,9999,"","available","year").size()==1 &&
          locSach(t,1,9999,"abc","","year").empty(),"Lọc trạng thái và kết quả trống");
    check(locSach(t,2020,2020,"SaCH","","title").at(0)->ma==7 &&
          locSach(t,2020,2020,"","","loans").at(0)->ma==2,"Merge Sort theo tên và theo lượt");
    NganXepMa stack;
    int x;
    check(!stack.pop(x),"Pop ngăn xếp trống");
    for(int i=1;i<=17;i++) stack.push(i);
    check(stack.size()==16 && stack.fromTop(15)==2 && stack.pop(x) && x==17,"Giữ đúng 16 lượt gần nhất và LIFO");
    stack.push(3);
    stack.xoa(3);
    check(stack.size()==14 && stack.fromTop(0)==16,"Loại tất cả lượt xem của mã bị xóa");
    fs::path p=fs::temp_directory_path()/("tv_v2_"+to_string(steady_clock::now().time_since_epoch().count())+".csv");
    check(luu(t,p.string()),"Ghi CSV mới");
    ifstream in(p);
    string line;
    bool ok=true;
    while(getline(in,line)) if(count(line.begin(),line.end(),';')!=7) ok=false;
    in.close();
    check(ok,"Mọi dòng có 8 cột");
    ofstream(p)<<tieuDe<<"\n;;;;;;Giao dich cu\n";
    check(nap(t,p.string()) && t.ganDay().front()=="Giao dich cu","Đọc lịch sử 7 cột từ bản cũ");
    fs::remove(p);
}

template<class F>
double doMs(F ham) {
    auto dau = steady_clock::now();
    ham();
    return duration<double,milli>(steady_clock::now() - dau).count();
}

void doHieuNang(int n) {
    ThuVien tv;
    mt19937 rd(42);
    double napMs = doMs([&] {
        for (int i = 1; i <= n; i++)
            tv.them(i,"Sach " + to_string(i),"Tac gia",1900 + rd() % 125,true);
        tv.ketThucNap();
    });
    const auto& ds = tv.danhSach();
    for (int i = 1; i < n; i++) {
        if (ds[i-1].nam > ds[i].nam || (ds[i-1].nam == ds[i].nam && ds[i-1].ma >= ds[i].ma))
            throw runtime_error("Sai thứ tự");
    }
    vector<int> ma(2000), nam(300);
    for (int& x : ma) x = 1 + rd() % (n * 2);
    for (int& x : nam) x = 1900 + rd() % 125;
    vector<const Sach*> p(ma.size()), q(ma.size());
    double bam = doMs([&] {
        for (size_t i = 0; i < ma.size(); i++) p[i] = tv.tim(ma[i]);
    });
    double quet = doMs([&] {
        for (size_t i = 0; i < ma.size(); i++)
            for (int j = 0; j < n; j++)
                if (ds[j].ma == ma[i]) {
                    q[i] = &ds[j];
                    break;
                }
    });
    check(p == q, "MC1 đối chiếu 2000 truy vấn, n = " + to_string(n));
    vector<vector<const Sach*>> a(nam.size()), b(nam.size());
    double nhanh = doMs([&] {
        for (size_t i = 0; i < nam.size(); i++) a[i] = tv.khoang(nam[i],nam[i]+1);
    });
    double cham = doMs([&] {
        for (size_t i = 0; i < nam.size(); i++)
            for (int j = 0; j < n; j++)
                if (ds[j].nam >= nam[i] && ds[j].nam <= nam[i]+1)
                    b[i].push_back(&ds[j]);
    });
    check(a == b, "MC2 đối chiếu 300 khoảng, n = " + to_string(n));
    cout << "n = " << n << " | Tạo và lập chỉ mục: " << napMs << " ms\n"
         << "MC1 | Băm: " << bam << " ms | Quét: " << quet << " ms\n"
         << "MC2 | Nhị phân và duyệt: " << nhanh << " ms | Quét: " << cham << " ms\n";
}

int main() {
    try {
        test();
        testBoSung();
        doHieuNang(10000);
        doHieuNang(100000);
        cout << "Tổng: " << tong << " kiểm tra đạt.\n";
    } catch (const exception& e) {
        cerr << "FAIL: " << e.what() << '\n';
        return 1;
    }
}
