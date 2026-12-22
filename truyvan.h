#pragma once
#include "thuvien.h"
#include <cctype>
#include <algorithm>

class NganXepMa {
    int data[16]{};
    size_t count = 0;
public:
    void push(int id) {
        if (count == 16) {
            for (int i = 1; i < 16; ++i) data[i-1] = data[i];
            --count;
        }
        data[count++] = id;
    }
    void xoa(int id) {
        size_t j = 0;
        for (size_t i = 0; i < count; ++i)
            if (data[i] != id) data[j++] = data[i];
        count = j;
    }
    bool pop(int& id) {
        if (!count) return false;
        id = data[--count];
        return true;
    }
    size_t size() const { return count; }
    int fromTop(size_t i) const { return data[count-1-i]; }
};

struct HeapItem {
    const Sach* sach;
    int diem;
};

class HangUuTien {
    vector<HeapItem> a;
    bool lonHon(const HeapItem& x, const HeapItem& y) const {
        if (x.diem != y.diem) return x.diem > y.diem;
        if (x.sach->luotMuon != y.sach->luotMuon) return x.sach->luotMuon > y.sach->luotMuon;
        return x.sach->ma < y.sach->ma;
    }
    void ha(size_t i) {
        while (i < a.size()) {
            size_t l = i * 2 + 1, r = l + 1, best = i;
            if (l < a.size() && lonHon(a[l], a[best])) best = l;
            if (r < a.size() && lonHon(a[r], a[best])) best = r;
            if (best == i) break;
            swap(a[i], a[best]);
            i = best;
        }
    }
public:
    void dung(const MangNam& ds, bool chiCho) {
        a.clear();
        for (int i = 0; i < ds.size(); ++i) {
            const Sach& s = ds[i];
            if (!s.cho.empty() || (!chiCho && s.luotMuon > 0))
                a.push_back({&s, static_cast<int>(s.cho.size())});
        }
        for (size_t i = a.size()/2; i > 0; --i) ha(i-1);
    }
    bool pop(HeapItem& out) {
        if (a.empty()) return false;
        out = a[0];
        a[0] = a.back();
        a.pop_back();
        ha(0);
        return true;
    }
};

inline vector<const Sach*> top5(const ThuVien& tv) {
    HangUuTien heap;
    heap.dung(tv.danhSach(), false);
    vector<const Sach*> kq;
    HeapItem x{};
    while (kq.size() < 5 && heap.pop(x)) kq.push_back(x.sach);
    return kq;
}

template<class T, class Less>
void mergeSortRange(vector<T>& a, vector<T>& temp, int left, int right, Less less) {
    if (right - left < 2) return;
    int mid = left + (right - left) / 2;
    mergeSortRange(a, temp, left, mid, less);
    mergeSortRange(a, temp, mid, right, less);
    int i = left, j = mid;
    for (int k = left; k < right; k++) {
        if (j == right || (i < mid && !less(a[j], a[i]))) temp[k] = a[i++];
        else temp[k] = a[j++];
    }
    for (int k = left; k < right; k++) a[k] = temp[k];
}

template<class T, class Less>
void mergeSort(vector<T>& a, Less less) {
    vector<T> temp(a.size());
    mergeSortRange(a, temp, 0, static_cast<int>(a.size()), less);
}

inline string lowerText(string s) {
    for (char& c : s) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}

inline vector<const Sach*> locSach(const ThuVien& tv, int from, int to,
                                   string term, string status, string sort) {
    term = lowerText(term);
    vector<const Sach*> books;
    for (auto s : tv.khoang(from, to)) {
        if (status == "available" && s->nguoiMuon) continue;
        if (status == "borrowed" && !s->nguoiMuon) continue;
        if (status == "waiting" && s->cho.empty()) continue;
        if (!term.empty() && lowerText(s->ten + " " + s->tacGia + " " + to_string(s->ma)).find(term) == string::npos) continue;
        books.push_back(s);
    }
    if (sort == "title") {
        mergeSort(books, [](const Sach* a, const Sach* b) {
            string x = lowerText(a->ten), y = lowerText(b->ten);
            if (x != y) return x < y;
            return a->ma < b->ma;
        });
    } else if (sort == "loans") {
        mergeSort(books, [](const Sach* a, const Sach* b) {
            if (a->luotMuon != b->luotMuon) return a->luotMuon > b->luotMuon;
            return a->ma < b->ma;
        });
    }
    return books;
}
