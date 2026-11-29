#pragma once
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <ctime>
#include <string>

// Các HÀM tiện ích dùng chung (không phải lớp): định dạng tiền, căn cột UTF-8, xử lý ngày.
namespace TienIch {

    // 1500000 -> "1.500.000 đ"
    inline std::string dinhDangTien(double tien) {
        long long v = static_cast<long long>(tien + 0.5);
        std::string so = std::to_string(v);
        std::string kq;
        int dem = 0;
        for (int i = static_cast<int>(so.size()) - 1; i >= 0; --i) {
            kq.insert(kq.begin(), so[i]);
            if (++dem % 3 == 0 && i > 0) kq.insert(kq.begin(), '.');
        }
        return kq + " đ";
    }

    // Đếm số KÝ TỰ (không phải số byte) của chuỗi UTF-8 để căn cột đúng với chữ có dấu
    inline int doDai(const std::string& s) {
        int n = 0;
        for (unsigned char c : s) {
            if ((c & 0xC0) != 0x80) ++n;
        }
        return n;
    }

    inline std::string canTrai(const std::string& s, int rong) {
        int n = doDai(s);
        return n >= rong ? s : s + std::string(rong - n, ' ');
    }

    inline std::string canPhai(const std::string& s, int rong) {
        int n = doDai(s);
        return n >= rong ? s : std::string(rong - n, ' ') + s;
    }

    inline std::string trim(const std::string& s) {
        size_t dau = 0, cuoi = s.size();
        while (dau < cuoi && std::isspace(static_cast<unsigned char>(s[dau]))) ++dau;
        while (cuoi > dau && std::isspace(static_cast<unsigned char>(s[cuoi - 1]))) --cuoi;
        return s.substr(dau, cuoi - dau);
    }

    inline std::string inHoa(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
                       [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        return s;
    }

    inline std::string inThuong(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return s;
    }

    // ===== Xử lý ngày: biểu diễn ngày bằng "số ngày kể từ 01/01/1970" để cộng/trừ dễ =====
    inline long long ngayThanhSo(int y, unsigned m, unsigned d) {
        y -= (m <= 2) ? 1 : 0;
        const long long era = (y >= 0 ? y : y - 399) / 400;
        const unsigned yoe = static_cast<unsigned>(y - era * 400);
        const unsigned doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
        const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
        return era * 146097 + static_cast<long long>(doe) - 719468;
    }

    inline void soThanhNgay(long long z, int& y, unsigned& m, unsigned& d) {
        z += 719468;
        const long long era = (z >= 0 ? z : z - 146096) / 146097;
        const unsigned doe = static_cast<unsigned>(z - era * 146097);
        const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
        const long long yy = static_cast<long long>(yoe) + era * 400;
        const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
        const unsigned mp = (5 * doy + 2) / 153;
        d = doy - (153 * mp + 2) / 5 + 1;
        m = mp < 10 ? mp + 3 : mp - 9;
        y = static_cast<int>(yy + (m <= 2 ? 1 : 0));
    }

    // Ngày hôm nay (theo giờ máy)
    inline long long homNay() {
        std::time_t t = std::time(nullptr);
        std::tm* lt = std::localtime(&t);
        return ngayThanhSo(lt->tm_year + 1900, static_cast<unsigned>(lt->tm_mon + 1),
                           static_cast<unsigned>(lt->tm_mday));
    }

    // Số ngày -> "dd/mm/yyyy"
    inline std::string dinhDangNgay(long long soNgay) {
        int y; unsigned m, d;
        soThanhNgay(soNgay, y, m, d);
        char buf[16];
        std::snprintf(buf, sizeof(buf), "%02u/%02u/%04d", d, m, y);
        return buf;
    }
}
