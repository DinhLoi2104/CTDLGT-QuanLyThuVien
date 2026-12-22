#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using Socket = SOCKET;
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
using Socket = int;
#endif
#include "luutru.h"
#include <algorithm>
#include <chrono>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using namespace std;
using Clock = chrono::steady_clock;

#ifdef _WIN32
void dongSocket(Socket s) { closesocket(s); }
#else
void dongSocket(Socket s) { close(s); }
#endif

string jsonEscape(const string& s) {
    string r;
    for (unsigned char c : s) {
        if (c == '"') r += "\\\"";
        else if (c == '\\') r += "\\\\";
        else if (c == '\n') r += "\\n";
        else if (c == '\r') r += "\\r";
        else if (c == '\t') r += "\\t";
        else if (c < 32) {
            const char* h = "0123456789abcdef";
            r += "\\u00";
            r += h[c >> 4];
            r += h[c & 15];
        } else r += static_cast<char>(c);
    }
    return r;
}

string lowerText(string s) {
    for (char& c : s) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}

string decodeUrl(const string& s) {
    string r;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '+' ) r += ' ';
        else if (s[i] == '%' && i + 2 < s.size()) {
            auto hex = [](char c) -> int {
                if (c >= '0' && c <= '9') return c - '0';
                if (c >= 'a' && c <= 'f') return c - 'a' + 10;
                if (c >= 'A' && c <= 'F') return c - 'A' + 10;
                return -1;
            };
            int a = hex(s[i + 1]), b = hex(s[i + 2]);
            if (a >= 0 && b >= 0) {
                r += static_cast<char>(a * 16 + b);
                i += 2;
            } else r += s[i];
        } else r += s[i];
    }
    return r;
}

map<string, string> parsePairs(const string& s) {
    map<string, string> r;
    size_t start = 0;
    while (start <= s.size()) {
        size_t end = s.find('&', start);
        string part = s.substr(start, end == string::npos ? string::npos : end - start);
        size_t eq = part.find('=');
        if (!part.empty()) r[decodeUrl(part.substr(0, eq))] = eq == string::npos ? "" : decodeUrl(part.substr(eq + 1));
        if (end == string::npos) break;
        start = end + 1;
    }
    return r;
}

string lowerHeader(string s) {
    for (char& c : s) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}

struct Request {
    string method;
    string path;
    string body;
    map<string, string> query;
    map<string, string> form;
};

bool nhanYeuCau(Socket client, Request& req) {
    string data;
    char buffer[8192];
    size_t headerEnd = string::npos;
    size_t contentLength = 0;
    while (true) {
#ifdef _WIN32
        int n = recv(client, buffer, sizeof(buffer), 0);
#else
        ssize_t n = recv(client, buffer, sizeof(buffer), 0);
#endif
        if (n <= 0) return false;
        data.append(buffer, static_cast<size_t>(n));
        if (data.size() > 2 * 1024 * 1024) return false;
        if (headerEnd == string::npos) {
            headerEnd = data.find("\r\n\r\n");
            if (headerEnd != string::npos) {
                string headers = data.substr(0, headerEnd);
                istringstream lines(headers);
                string first;
                getline(lines, first);
                istringstream firstLine(first);
                firstLine >> req.method >> req.path;
                string line;
                while (getline(lines, line)) {
                    size_t colon = line.find(':');
                    if (colon == string::npos) continue;
                    string key = lowerHeader(line.substr(0, colon));
                    string value = line.substr(colon + 1);
                    while (!value.empty() && (value.front() == ' ' || value.front() == '\t')) value.erase(value.begin());
                    if (key == "content-length") contentLength = static_cast<size_t>(max(0, atoi(value.c_str())));
                }
            }
        }
        if (headerEnd != string::npos && data.size() >= headerEnd + 4 + contentLength) break;
    }
    if (req.method.empty() || req.path.empty()) return false;
    size_t q = req.path.find('?');
    if (q != string::npos) {
        req.query = parsePairs(req.path.substr(q + 1));
        req.path.resize(q);
    }
    if (headerEnd != string::npos && contentLength) req.body = data.substr(headerEnd + 4, contentLength);
    req.form = parsePairs(req.body);
    return true;
}

void guiPhanHoi(Socket client, int code, const string& type, const string& body) {
    string status = code == 200 ? "OK" : code == 400 ? "Bad Request" : code == 404 ? "Not Found" : code == 405 ? "Method Not Allowed" : "Internal Server Error";
    ostringstream out;
    out << "HTTP/1.1 " << code << ' ' << status << "\r\n"
        << "Content-Type: " << type << "; charset=utf-8\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "Cache-Control: no-store\r\n"
        << "Connection: close\r\n\r\n" << body;
    string response = out.str();
    size_t sent = 0;
    while (sent < response.size()) {
#ifdef _WIN32
        int n = send(client, response.data() + sent, static_cast<int>(min<size_t>(response.size() - sent, 1 << 20)), 0);
#else
        ssize_t n = send(client, response.data() + sent, response.size() - sent, 0);
#endif
        if (n <= 0) break;
        sent += static_cast<size_t>(n);
    }
}

string jsonBook(const Sach& s) {
    ostringstream o;
    o << "{\"id\":" << s.ma
      << ",\"title\":\"" << jsonEscape(s.ten)
      << "\",\"author\":\"" << jsonEscape(s.tacGia)
      << "\",\"year\":" << s.nam
      << ",\"loans\":" << s.luotMuon
      << ",\"borrowed\":" << (s.nguoiMuon ? "true" : "false")
      << ",\"borrower\":" << s.nguoiMuon
      << ",\"available\":" << (s.nguoiMuon ? "false" : "true")
      << ",\"waiting\":[";
    bool first = true;
    for (int x : s.cho) {
        if (!first) o << ',';
        first = false;
        o << x;
    }
    o << "],\"waitingCount\":" << s.cho.size() << '}';
    return o.str();
}

string jsonMessage(bool ok, const string& message) {
    return string("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + jsonEscape(message) + "\"}";
}

int getInt(const map<string, string>& m, const string& key, int fallback = 0) {
    auto i = m.find(key);
    if (i == m.end() || i->second.empty()) return fallback;
    char* end = nullptr;
    long v = strtol(i->second.c_str(), &end, 10);
    if (!end || *end || v < -2147483647L || v > 2147483647L) return fallback;
    return static_cast<int>(v);
}

string getText(const map<string, string>& m, const string& key) {
    auto i = m.find(key);
    return i == m.end() ? "" : i->second;
}

class NganXepMa {
    int* data = nullptr;
    size_t count = 0;
    size_t capacity = 0;
public:
    NganXepMa() : data(new int[16]), capacity(16) {}
    ~NganXepMa() { delete[] data; }
    NganXepMa(const NganXepMa&) = delete;
    NganXepMa& operator=(const NganXepMa&) = delete;
    void push(int value) {
        if (count == capacity) {
            size_t next = capacity * 2;
            int* fresh = new int[next];
            for (size_t i = 0; i < count; i++) fresh[i] = data[i];
            delete[] data;
            data = fresh;
            capacity = next;
        }
        data[count++] = value;
    }
    bool pop(int& value) {
        if (!count) return false;
        value = data[--count];
        return true;
    }
    size_t size() const { return count; }
    int fromTop(size_t offset) const { return data[count - 1 - offset]; }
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
public:
    void push(HeapItem x) {
        a.push_back(x);
        size_t i = a.size() - 1;
        while (i > 0) {
            size_t p = (i - 1) / 2;
            if (!lonHon(a[i], a[p])) break;
            swap(a[i], a[p]);
            i = p;
        }
    }
    bool pop(HeapItem& out) {
        if (a.empty()) return false;
        out = a[0];
        a[0] = a.back();
        a.pop_back();
        size_t i = 0;
        while (i < a.size()) {
            size_t l = i * 2 + 1, r = l + 1, best = i;
            if (l < a.size() && lonHon(a[l], a[best])) best = l;
            if (r < a.size() && lonHon(a[r], a[best])) best = r;
            if (best == i) break;
            swap(a[i], a[best]);
            i = best;
        }
        return true;
    }
};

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

string danhSachSach(const ThuVien& tv, const map<string, string>& q) {
    int from = max(1, getInt(q, "from", 1));
    int to = min(9999, getInt(q, "to", 9999));
    string term = lowerText(getText(q, "q"));
    string status = getText(q, "status");
    string sort = getText(q, "sort");
    int page = max(1, getInt(q, "page", 1));
    int limit = min(100, max(5, getInt(q, "limit", 10)));
    vector<const Sach*> books;
    if (from <= to) books = tv.khoang(from, to);
    for (auto i = books.begin(); i != books.end();) {
        const Sach& s = **i;
        string id = to_string(s.ma);
        string hay = lowerText(s.ten + " " + s.tacGia + " " + id);
        bool match = term.empty() || hay.find(term) != string::npos;
        bool state = status.empty() || (status == "available" && !s.nguoiMuon) || (status == "borrowed" && s.nguoiMuon) || (status == "waiting" && !s.cho.empty());
        if (!match || !state) i = books.erase(i);
        else ++i;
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
    size_t total = books.size();
    size_t begin = min(total, static_cast<size_t>((page - 1) * limit));
    size_t end = min(total, begin + static_cast<size_t>(limit));
    ostringstream out;
    out << "{\"items\":[";
    for (size_t i = begin; i < end; i++) {
        if (i > begin) out << ',';
        out << jsonBook(*books[i]);
    }
    out << "],\"total\":" << total << ",\"page\":" << page << ",\"limit\":" << limit << '}';
    return out.str();
}

string dashboard(const ThuVien& tv) {
    const auto& ds = tv.danhSach();
    int total = ds.size(), borrowed = 0, waiting = 0, loans = 0;
    HangUuTien heap;
    for (int i = 0; i < ds.size(); i++) {
        const Sach& s = ds[i];
        borrowed += s.nguoiMuon != 0;
        waiting += static_cast<int>(s.cho.size());
        loans += s.luotMuon;
        if (s.luotMuon || !s.cho.empty()) heap.push({&s, static_cast<int>(s.cho.size())});
    }
    ostringstream out;
    out << "{\"total\":" << total << ",\"available\":" << total - borrowed
        << ",\"borrowed\":" << borrowed << ",\"waiting\":" << waiting
        << ",\"loanCount\":" << loans << ",\"recent\":[";
    bool first = true;
    for (const string& item : tv.ganDay()) {
        if (!first) out << ',';
        first = false;
        out << '"' << jsonEscape(item) << '"';
    }
    out << "],\"popular\":[";
    first = true;
    HeapItem item{};
    int count = 0;
    while (count < 5 && heap.pop(item)) {
        if (!first) out << ',';
        first = false;
        out << "{\"id\":" << item.sach->ma << ",\"title\":\"" << jsonEscape(item.sach->ten)
            << "\",\"loans\":" << item.sach->luotMuon << ",\"waiting\":" << item.sach->cho.size() << '}';
        count++;
    }
    out << "]}";
    return out.str();
}

string priorityList(const ThuVien& tv) {
    HangUuTien heap;
    const auto& ds = tv.danhSach();
    for (int i = 0; i < ds.size(); i++) if (!ds[i].cho.empty()) heap.push({&ds[i], static_cast<int>(ds[i].cho.size())});
    ostringstream out;
    out << "{\"items\":[";
    HeapItem item{};
    bool first = true;
    while (heap.pop(item)) {
        if (!first) out << ',';
        first = false;
        out << "{\"id\":" << item.sach->ma << ",\"title\":\"" << jsonEscape(item.sach->ten)
            << "\",\"waiting\":[";
        bool f = true;
        for (int card : item.sach->cho) {
            if (!f) out << ',';
            f = false;
            out << card;
        }
        out << "],\"count\":" << item.sach->cho.size() << '}';
    }
    out << "]}";
    return out.str();
}

string benchmarkData() {
    static string cached;
    if (!cached.empty()) return cached;
    ostringstream out;
    out << "{\"results\":[";
    int sizes[] = {10000, 100000};
    for (int z = 0; z < 2; z++) {
        int n = sizes[z];
        ThuVien test;
        for (int i = 1; i <= n; i++) test.them(i, "Tai lieu " + to_string(i), "Tac gia mau", 1800 + i / 1000, true);
        test.ketThucNap();
        const auto& ds = test.danhSach();
        vector<int> ids(200);
        for (int i = 0; i < 200; i++) ids[i] = 1 + ((i * 7919) % n);
        volatile int sink = 0;
        vector<const Sach*> hashed(ids.size()), scanned(ids.size());
        auto start = Clock::now();
        for (size_t i = 0; i < ids.size(); i++) {
            hashed[i] = test.tim(ids[i]);
            if (hashed[i]) sink += hashed[i]->ma;
        }
        double hashMs = chrono::duration<double, milli>(Clock::now() - start).count();
        start = Clock::now();
        for (size_t i = 0; i < ids.size(); i++) {
            for (int j = 0; j < n; j++) if (ds[j].ma == ids[i]) {
                scanned[i] = &ds[j];
                sink += ds[j].ma;
                break;
            }
        }
        double linearMs = chrono::duration<double, milli>(Clock::now() - start).count();
        if (hashed != scanned) throw runtime_error("MC1 benchmark validation failed");
        vector<pair<int, int>> ranges(100);
        for (int i = 0; i < 100; i++) {
            int y = 1800 + ((i * 7) % max(1, n / 1000));
            ranges[i] = {y, y + 1};
        }
        vector<vector<int>> binaryIds(ranges.size()), scanIds(ranges.size());
        start = Clock::now();
        for (size_t i = 0; i < ranges.size(); i++) {
            auto found = test.khoang(ranges[i].first, ranges[i].second);
            for (const Sach* s : found) binaryIds[i].push_back(s->ma);
        }
        double binaryMs = chrono::duration<double, milli>(Clock::now() - start).count();
        start = Clock::now();
        for (size_t i = 0; i < ranges.size(); i++) {
            for (int j = 0; j < n; j++) if (ds[j].nam >= ranges[i].first && ds[j].nam <= ranges[i].second) scanIds[i].push_back(ds[j].ma);
        }
        double scanMs = chrono::duration<double, milli>(Clock::now() - start).count();
        if (binaryIds != scanIds || sink == -1) throw runtime_error("MC2 benchmark validation failed");
        if (z) out << ',';
        out << "{\"n\":" << n << ",\"hash\":" << hashMs << ",\"linear\":" << linearMs
            << ",\"binary\":" << binaryMs << ",\"scan\":" << scanMs
            << ",\"lookupQueries\":200,\"rangeQueries\":100}";
    }
    out << "],\"note\":\"Thoi gian do truc tiep tren may dang chay, chi la minh chung thuc nghiem.\"}";
    cached = out.str();
    return cached;
}

string htmlFile() {
    ifstream f("web/index.html", ios::binary);
    if (!f) return "<!doctype html><meta charset=utf-8><h1>Khong tim thay web/index.html</h1>";
    return string((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
}

void handle(Socket client, ThuVien& tv, NganXepMa& views, const string& dataFile) {
    Request r;
    if (!nhanYeuCau(client, r)) {
        guiPhanHoi(client, 400, "application/json", jsonMessage(false, "Yêu cầu không hợp lệ"));
        return;
    }
    string body;
    int code = 200;
    string type = "application/json";
    if (r.method == "GET" && (r.path == "/" || r.path == "/index.html")) {
        type = "text/html";
        body = htmlFile();
    } else if (r.method == "GET" && r.path == "/api/dashboard") {
        body = dashboard(tv);
    } else if (r.method == "GET" && r.path == "/api/books") {
        body = danhSachSach(tv, r.query);
    } else if (r.method == "GET" && r.path == "/api/book") {
        const Sach* s = tv.tim(getInt(r.query, "id"));
        if (!s) { code = 404; body = jsonMessage(false, "Không tìm thấy tài liệu"); }
        else body = jsonBook(*s);
    } else if (r.method == "GET" && r.path == "/api/priority") {
        body = priorityList(tv);
    } else if (r.method == "GET" && r.path == "/api/recent") {
        ostringstream out;
        out << "{\"items\":[";
        bool first = true;
        for (size_t i = 0; i < views.size(); i++) {
            const Sach* s = tv.tim(views.fromTop(i));
            if (!s) continue;
            if (!first) out << ',';
            first = false;
            out << jsonBook(*s);
        }
        out << "]}";
        body = out.str();
    } else if (r.method == "GET" && r.path == "/api/benchmark") {
        body = benchmarkData();
    } else if (r.method == "POST" && r.path == "/api/view") {
        int id = getInt(r.form, "id");
        if (!tv.tim(id)) { code = 404; body = jsonMessage(false, "Không tìm thấy tài liệu"); }
        else { views.push(id); body = jsonMessage(true, "Đã ghi nhận vào ngăn xếp tra cứu gần đây"); }
    } else if (r.method == "POST" && r.path == "/api/recent/pop") {
        int id = 0;
        if (!views.pop(id)) body = jsonMessage(false, "Ngăn xếp tra cứu đang trống");
        else body = string("{\"ok\":true,\"id\":") + to_string(id) + '}';
    } else if (r.method == "POST" && r.path == "/api/book") {
        int id = getInt(r.form, "id"), year = getInt(r.form, "year");
        bool ok = tv.them(id, getText(r.form, "title"), getText(r.form, "author"), year);
        if (ok && !luu(tv, dataFile)) { code = 500; body = jsonMessage(false, "Đã thêm trong bộ nhớ nhưng không ghi được CSV"); }
        else body = jsonMessage(ok, ok ? "Đã thêm tài liệu vào kho" : "Mã trùng hoặc thông tin không hợp lệ");
    } else if (r.method == "PUT" && r.path == "/api/book") {
        int id = getInt(r.form, "id"), year = getInt(r.form, "year");
        bool ok = tv.sua(id, getText(r.form, "title"), getText(r.form, "author"), year);
        if (ok && !luu(tv, dataFile)) { code = 500; body = jsonMessage(false, "Đã cập nhật trong bộ nhớ nhưng không ghi được CSV"); }
        else body = jsonMessage(ok, ok ? "Đã cập nhật tài liệu" : "Không thể cập nhật, hãy kiểm tra mã và thông tin nhập");
    } else if (r.method == "DELETE" && r.path == "/api/book") {
        int id = getInt(r.query, "id");
        bool ok = tv.xoa(id);
        if (ok && !luu(tv, dataFile)) { code = 500; body = jsonMessage(false, "Đã xóa trong bộ nhớ nhưng không ghi được CSV"); }
        else body = jsonMessage(ok, ok ? "Đã xóa tài liệu" : "Không thể xóa sách đang mượn, có người chờ hoặc mã không tồn tại");
    } else if (r.method == "POST" && r.path == "/api/borrow") {
        bool ok = tv.muon(getInt(r.form, "id"), getInt(r.form, "card"));
        if (ok && !luu(tv, dataFile)) { code = 500; body = jsonMessage(false, "Không ghi được dữ liệu"); }
        else body = jsonMessage(ok, ok ? "Mượn tài liệu thành công" : "Không thể mượn: mã sách sai, thẻ sai hoặc sách đang được mượn");
    } else if (r.method == "POST" && r.path == "/api/return") {
        int id = getInt(r.form, "id"), card = getInt(r.form, "card");
        bool ok = tv.tra(id, card);
        const Sach* s = tv.tim(id);
        string message = ok ? (s && s->nguoiMuon ? "Trả thành công. Sách đã tự động chuyển cho thẻ " + to_string(s->nguoiMuon) : "Trả tài liệu thành công, sách đã sẵn sàng") : "Không thể trả: mã thẻ không khớp người đang mượn";
        if (ok && !luu(tv, dataFile)) { code = 500; body = jsonMessage(false, "Không ghi được dữ liệu"); }
        else body = jsonMessage(ok, message);
    } else if (r.method == "POST" && r.path == "/api/waitlist") {
        bool ok = tv.datCho(getInt(r.form, "id"), getInt(r.form, "card"));
        if (ok && !luu(tv, dataFile)) { code = 500; body = jsonMessage(false, "Không ghi được dữ liệu"); }
        else body = jsonMessage(ok, ok ? "Đã thêm thẻ vào cuối hàng chờ" : "Không thể đặt chỗ: sách chưa được mượn hoặc thẻ đã có trong hàng");
    } else if (r.method == "DELETE" && r.path == "/api/waitlist") {
        bool ok = tv.huyCho(getInt(r.query, "id"), getInt(r.query, "card"));
        if (ok && !luu(tv, dataFile)) { code = 500; body = jsonMessage(false, "Không ghi được dữ liệu"); }
        else body = jsonMessage(ok, ok ? "Đã hủy lượt chờ" : "Không tìm thấy thẻ trong hàng chờ");
    } else {
        code = 404;
        body = jsonMessage(false, "Không tìm thấy chức năng này");
    }
    guiPhanHoi(client, code, type, body);
}

int main() {
#ifdef _WIN32
    WSADATA wsa{};
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cerr << "Không thể khởi tạo Winsock.\n";
        return 1;
    }
#endif
    const string dataFile = "sach.csv";
    ThuVien tv;
    if (fs::exists(dataFile) && !nap(tv, dataFile)) {
        cerr << "Không đọc được sach.csv. Hãy kiểm tra định dạng.\n";
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }
    Socket server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
#ifdef _WIN32
    if (server == INVALID_SOCKET) {
#else
    if (server < 0) {
#endif
        cerr << "Không tạo được máy chủ.\n";
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }
    int reuse = 1;
#ifdef _WIN32
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));
#else
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
#endif
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons(8765);
    if (::bind(server, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0 || listen(server, 16) != 0) {
        cerr << "Không mở được cổng 8765. Có thể cổng đang được sử dụng.\n";
        dongSocket(server);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }
    cout << "Thu vien dang chay tai http://127.0.0.1:8765\n";
    cout << "Giu cua so nay mo trong khi su dung. Nhan Ctrl+C de dung.\n";
    NganXepMa views;
    while (true) {
        sockaddr_in clientAddress{};
#ifdef _WIN32
        int clientLength = sizeof(clientAddress);
#else
        socklen_t clientLength = sizeof(clientAddress);
#endif
        Socket client = accept(server, reinterpret_cast<sockaddr*>(&clientAddress), &clientLength);
#ifdef _WIN32
        if (client == INVALID_SOCKET) continue;
#else
        if (client < 0) continue;
#endif
        handle(client, tv, views, dataFile);
        dongSocket(client);
    }
    dongSocket(server);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
