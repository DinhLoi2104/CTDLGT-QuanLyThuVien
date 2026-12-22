#pragma once
#include "thuvien.h"
#include <fstream>
#include <sstream>
#include <filesystem>
namespace fs = std::filesystem;

inline const string tieuDe = "ma;ten;tac_gia;nam;luot_muon;the_muon;hang_cho;giao_dich";
inline const string tieuDeCu = "ma;ten;tac_gia;nam;the_muon;hang_cho;giao_dich";

inline int docSo(const string& t) {
    istringstream in(t);
    int x;
    char du;
    if (!(in >> x) || (in >> du)) return -1;
    return x;
}

inline bool nap(ThuVien& tv, const string& file) {
    ifstream f(file);
    string dong;
    ThuVien moi;
    if (!getline(f, dong)) return false;
    if (!dong.empty() && dong.back() == '\r') dong.pop_back();
    bool dinhDangCu = dong == tieuDeCu;
    if (!dinhDangCu && dong != tieuDe) return false;
    while (getline(f, dong)) {
        if (!dong.empty() && dong.back() == '\r') dong.pop_back();
        if (dong.empty()) continue;
        if (dong.substr(0, 6) == ";;;;;;") {
            if (!moi.napSuKien(dong.substr(6))) return false;
            continue;
        }
        istringstream in(dong);
        string c[7];
        int soCot = dinhDangCu ? 6 : 7;
        for (int i = 0; i < soCot; i++) if (!getline(in, c[i], ';')) return false;
        if (dong.back() != ';' || in.peek() != EOF) return false;
        int ma = docSo(c[0]);
        int nam = docSo(c[3]);
        int luot = dinhDangCu ? 0 : docSo(c[4]);
        int the = docSo(c[dinhDangCu ? 4 : 5]);
        string hang = c[dinhDangCu ? 5 : 6];
        if (!moi.them(ma, c[1], c[2], nam, true)) return false;
        if (!moi.khoiPhuc(ma, the, luot)) return false;
        istringstream q(hang);
        string maThe;
        while (q >> maThe) if (!moi.datCho(ma, docSo(maThe))) return false;
    }
    if (f.bad()) return false;
    moi.ketThucNap();
    tv = move(moi);
    return true;
}

inline bool luu(const ThuVien& tv, const string& file) {
    string tam = file + ".tmp";
    ofstream f(tam);
    f << tieuDe << '\n';
    const auto& ds = tv.danhSach();
    for (int i = 0; i < ds.size(); i++) {
        const Sach& s = ds[i];
        f << s.ma << ';' << s.ten << ';' << s.tacGia << ';' << s.nam
          << ';' << s.luotMuon << ';' << s.nguoiMuon << ';';
        for (int the : s.cho) f << the << ' ';
        f << ";\n";
    }
    for (const string& t : tv.ganDay()) f << ";;;;;;" << t << '\n';
    f.close();
    if (!f) return false;
    error_code loi;
    fs::rename(tam, file, loi);
    if (loi) {
        fs::remove(file, loi);
        loi.clear();
        fs::rename(tam, file, loi);
    }
    return !loi;
}
