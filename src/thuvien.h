#pragma once
#include <string>
#include <vector>
#include <memory>
#include <deque>
#include <stdexcept>
using namespace std;

struct Sach {
    int ma;
    string ten, tacGia;
    int nam;
    int nguoiMuon = 0;
    int luotMuon = 0;
    deque<int> cho;
    Sach* tiep = nullptr;
};

class BangBam {
    vector<Sach*> o = vector<Sach*>(17, nullptr);
    size_t soLuong = 0;

    void noi(Sach* s) {
        size_t i = s->ma % o.size();
        s->tiep = o[i];
        o[i] = s;
    }

    void moRong() {
        vector<Sach*> cu = move(o);
        o.assign(cu.size() * 2 + 1, nullptr);
        for (Sach* s : cu) {
            while (s) {
                Sach* sau = s->tiep;
                noi(s);
                s = sau;
            }
        }
    }

public:
    Sach* tim(int ma) const {
        if (ma <= 0) return nullptr;
        Sach* s = o[ma % o.size()];
        while (s && s->ma != ma) s = s->tiep;
        return s;
    }

    void them(Sach* s) {
        if (soLuong >= o.size()) moRong();
        noi(s);
        soLuong++;
    }

    void xoa(int ma) {
        size_t i = ma % o.size();
        Sach* truoc = nullptr;
        Sach* s = o[i];
        while (s && s->ma != ma) {
            truoc = s;
            s = s->tiep;
        }
        if (!s) return;
        if (truoc) truoc->tiep = s->tiep;
        else o[i] = s->tiep;
        soLuong--;
    }
};

class MangNam {
    vector<unique_ptr<Sach>> a;

    bool truoc(const Sach& x, const Sach& y) const {
        if (x.nam != y.nam) return x.nam < y.nam;
        return x.ma < y.ma;
    }

    void sapXep(int l, int r, vector<unique_ptr<Sach>>& tam) {
        if (r - l < 2) return;
        int m = (l + r) / 2;
        sapXep(l, m, tam);
        sapXep(m, r, tam);
        int i = l, j = m;
        for (int k = l; k < r; k++) {
            if (j == r || (i < m && truoc(*a[i], *a[j])))
                tam[k] = move(a[i++]);
            else tam[k] = move(a[j++]);
        }
        for (int k = l; k < r; k++) a[k] = move(tam[k]);
    }

public:
    int size() const { return int(a.size()); }
    const Sach& operator[](int i) const { return *a[i]; }

    void napCuoi(unique_ptr<Sach> s) {
        a.push_back(move(s));
    }

    void sapXep() {
        vector<unique_ptr<Sach>> tam(a.size());
        sapXep(0, size(), tam);
    }

    int dauNam(int nam) const {
        int l = 0, r = size();
        while (l < r) {
            int m = l + (r - l) / 2;
            if (a[m]->nam < nam) l = m + 1;
            else r = m;
        }
        return l;
    }

    void chen(unique_ptr<Sach> s) {
        int i = size();
        a.push_back(nullptr);
        while (i > 0 && truoc(*s, *a[i - 1])) {
            a[i] = move(a[i - 1]);
            i--;
        }
        a[i] = move(s);
    }

    unique_ptr<Sach> lay(const Sach& s) {
        int i = dauNam(s.nam);
        while (i < size() && a[i]->ma != s.ma) i++;
        if (i == size()) throw logic_error("Sai chỉ mục");
        auto p = move(a[i]);
        for (; i + 1 < size(); i++) a[i] = move(a[i + 1]);
        a.pop_back();
        return p;
    }
};

inline bool hopLe(const string& t) {
    return t.find_first_not_of(" \t") != string::npos &&
           t.find_first_of(";\r\n\"") == string::npos;
}

class ThuVien {
    BangBam bang;
    MangNam ds;
    deque<string> lichSu;

    void ghi(string hanhDong, const Sach& s, int the) {
        lichSu.push_front(hanhDong + " | " + to_string(s.ma) + " - " + s.ten +
                          " | Thẻ " + to_string(the));
        if (lichSu.size() > 5) lichSu.pop_back();
    }

public:
    const MangNam& danhSach() const { return ds; }
    const deque<string>& ganDay() const { return lichSu; }
    const Sach* tim(int ma) const { return bang.tim(ma); }

    vector<const Sach*> khoang(int tu, int den) const {
        vector<const Sach*> kq;
        for (int i = ds.dauNam(tu); i < ds.size() && ds[i].nam <= den; i++)
            kq.push_back(&ds[i]);
        return kq;
    }

    bool them(int ma, string ten, string tg, int nam, bool nap = false) {
        if (ma <= 0 || tim(ma) || !hopLe(ten) || !hopLe(tg) || nam < 1 || nam > 9999)
            return false;
        auto s = make_unique<Sach>();
        s->ma = ma;
        s->ten = ten;
        s->tacGia = tg;
        s->nam = nam;
        bang.them(s.get());
        if (nap) ds.napCuoi(move(s));
        else ds.chen(move(s));
        return true;
    }

    void ketThucNap() { ds.sapXep(); }

    bool sua(int ma, string ten, string tg, int nam) {
        Sach* s = bang.tim(ma);
        if (!s || !hopLe(ten) || !hopLe(tg) || nam < 1 || nam > 9999) return false;
        auto p = ds.lay(*s);
        p->ten = ten;
        p->tacGia = tg;
        p->nam = nam;
        ds.chen(move(p));
        return true;
    }

    bool xoa(int ma) {
        Sach* s = bang.tim(ma);
        if (!s || s->nguoiMuon || !s->cho.empty()) return false;
        bang.xoa(ma);
        ds.lay(*s);
        return true;
    }

    bool muon(int ma, int the) {
        Sach* s = bang.tim(ma);
        if (!s || the <= 0 || s->nguoiMuon || s->luotMuon == 2147483647) return false;
        s->nguoiMuon = the;
        s->luotMuon++;
        ghi("Mượn", *s, the);
        return true;
    }

    bool datCho(int ma, int the) {
        Sach* s = bang.tim(ma);
        if (!s || !s->nguoiMuon || the <= 0 || s->nguoiMuon == the) return false;
        for (int x : s->cho) if (x == the) return false;
        s->cho.push_back(the);
        return true;
    }

    bool huyCho(int ma, int the) {
        Sach* s = bang.tim(ma);
        if (!s) return false;
        for (auto i = s->cho.begin(); i != s->cho.end(); ++i) {
            if (*i == the) {
                s->cho.erase(i);
                return true;
            }
        }
        return false;
    }

    bool tra(int ma, int the) {
        Sach* s = bang.tim(ma);
        if (!s || the <= 0 || s->nguoiMuon != the) return false;
        if (!s->cho.empty() && s->luotMuon == 2147483647) return false;
        s->nguoiMuon = 0;
        ghi("Trả", *s, the);
        if (!s->cho.empty()) {
            int tiep = s->cho.front();
            s->cho.pop_front();
            muon(ma, tiep);
        }
        return true;
    }

    bool khoiPhuc(int ma, int the, int luot = 0) {
        Sach* s = bang.tim(ma);
        if (!s || the < 0 || luot < 0 || s->nguoiMuon) return false;
        s->nguoiMuon = the;
        s->luotMuon = luot;
        return true;
    }

    bool napSuKien(string t) {
        if (!hopLe(t) || lichSu.size() >= 5) return false;
        lichSu.push_back(t);
        return true;
    }
};
