#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "DangKyGoi.h"
#include "GoiTap.h"
#include "TienIch.h"

// Chương trình chính (console). Dự án chỉ có 2 lớp: GoiTap và DangKyGoi.
// Phần quản lý (thêm/sửa/xóa gói, đăng ký/gia hạn/hủy) viết bằng các hàm trong file này.

static std::vector<GoiTap> dsGoi;
static std::vector<DangKyGoi> dsDangKy;
// Hội viên mẫu: mã -> họ tên (thay bằng dữ liệu từ phần Hội viên của nhóm khi ghép code)
static std::map<std::string, std::string> hoiViens;
static int boDemMa = 0;

// ===== Hàm hỗ trợ nhập liệu =====
static std::string docDong() {
    std::string s;
    if (!std::getline(std::cin, s)) {
        std::cout << "\nKết thúc nhập liệu. Tạm biệt!\n";
        std::exit(0);
    }
    return TienIch::trim(s);
}

static bool phanTichSo(const std::string& s, int& kq) {
    try {
        size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) return false;
        kq = v;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

static bool phanTichTien(const std::string& s, double& kq) {
    try {
        size_t pos = 0;
        double v = std::stod(s, &pos);
        if (pos != s.size()) return false;
        kq = v;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

static std::string docChuoi(const std::string& loiNhac) {
    while (true) {
        std::cout << loiNhac;
        std::string s = docDong();
        if (!s.empty()) return s;
        std::cout << "Không được để trống, nhập lại.\n";
    }
}

static std::string docChuoiTuyChon(const std::string& loiNhac) {
    std::cout << loiNhac;
    return docDong();
}

static int docSo(const std::string& loiNhac) {
    while (true) {
        std::cout << loiNhac;
        int kq;
        if (phanTichSo(docDong(), kq)) return kq;
        std::cout << "Vui lòng nhập một số nguyên.\n";
    }
}

static double docTien(const std::string& loiNhac) {
    while (true) {
        std::cout << loiNhac;
        double kq;
        if (phanTichTien(docDong(), kq)) return kq;
        std::cout << "Vui lòng nhập một số hợp lệ (ví dụ 300000).\n";
    }
}

// Trả về -1 nếu người dùng nhấn Enter (giữ nguyên giá trị cũ)
static double docTienTuyChon(const std::string& loiNhac) {
    while (true) {
        std::cout << loiNhac;
        std::string s = docDong();
        if (s.empty()) return -1;
        double kq;
        if (!phanTichTien(s, kq)) {
            std::cout << "Vui lòng nhập một số hợp lệ hoặc Enter để bỏ qua.\n";
        } else if (kq <= 0) {
            std::cout << "Giá phải lớn hơn 0.\n";
        } else {
            return kq;
        }
    }
}

// ===== Hàm tìm kiếm / thống kê (trả về chỉ số trong vector, -1 nếu không có) =====
static int timGoi(const std::string& ma) {
    std::string k = TienIch::inHoa(TienIch::trim(ma));
    for (size_t i = 0; i < dsGoi.size(); ++i) {
        if (dsGoi[i].getMaGoi() == k) return static_cast<int>(i);
    }
    return -1;
}

static int timDangKy(const std::string& ma) {
    std::string k = TienIch::inHoa(TienIch::trim(ma));
    for (size_t i = 0; i < dsDangKy.size(); ++i) {
        if (TienIch::inHoa(dsDangKy[i].getMaDangKy()) == k) return static_cast<int>(i);
    }
    return -1;
}

static int timDangKyConHan(const std::string& maHoiVien) {
    std::string k = TienIch::inHoa(maHoiVien);
    for (size_t i = 0; i < dsDangKy.size(); ++i) {
        if (TienIch::inHoa(dsDangKy[i].getMaHoiVien()) == k && dsDangKy[i].conHan()) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Đếm số đăng ký còn hạn đang dùng một gói (để chặn xóa gói đang có người dùng)
static int demDangKyConHanTheoGoi(const std::string& maGoi) {
    std::string k = TienIch::inHoa(TienIch::trim(maGoi));
    int dem = 0;
    for (size_t i = 0; i < dsDangKy.size(); ++i) {
        if (dsDangKy[i].getGoiTap().getMaGoi() == k && dsDangKy[i].conHan()) ++dem;
    }
    return dem;
}

// Tổng tiền thu được (không tính các đăng ký đã hủy)
static double tongDoanhThu() {
    double tong = 0;
    for (size_t i = 0; i < dsDangKy.size(); ++i) {
        if (dsDangKy[i].getTrangThai() != DangKyGoi::TrangThai::DA_HUY) {
            tong += dsDangKy[i].getTongDaThanhToan();
        }
    }
    return tong;
}

// ===== Hiển thị =====
static void hienThiDanhSachGoi(const std::vector<GoiTap>& ds) {
    if (ds.empty()) {
        std::cout << "(Không có gói tập nào)\n";
        return;
    }
    std::cout << TienIch::canTrai("Mã", 6) << " | " << TienIch::canTrai("Loại", 11) << " | "
              << TienIch::canTrai("Tên gói", 20) << " | " << TienIch::canPhai("Thời hạn", 9)
              << " | " << TienIch::canPhai("Giá", 14) << "\n";
    std::cout << std::string(72, '-') << "\n";
    for (size_t i = 0; i < ds.size(); ++i) ds[i].hienThiThongTin();
}

static void hienThiDanhSachDangKy(const std::vector<DangKyGoi>& ds) {
    if (ds.empty()) {
        std::cout << "(Không có đăng ký nào)\n";
        return;
    }
    std::cout << TienIch::canTrai("Mã ĐK", 6) << " | " << TienIch::canTrai("Hội viên", 25)
              << " | " << TienIch::canTrai("Gói", 18) << " | "
              << TienIch::canTrai("Thời gian", 24) << " | " << TienIch::canTrai("T.thái", 8)
              << " | " << TienIch::canPhai("Đã trả", 14) << "\n";
    std::cout << std::string(110, '-') << "\n";
    for (size_t i = 0; i < ds.size(); ++i) std::cout << ds[i].toString() << "\n";
}

// ===== Chức năng gói tập =====
static void themGoiTap() {
    std::cout << "Loại gói: 1. Theo tháng   2. Theo buổi   3. VIP (có PT)\n";
    int loai = docSo("Chọn loại: ");
    if (loai < 1 || loai > 3) {
        throw std::invalid_argument("Loại gói không hợp lệ");
    }
    std::string ma = docChuoi("Mã gói: ");
    if (timGoi(ma) >= 0) {
        std::cout << "Mã gói đã tồn tại, không thêm.\n";
        return;
    }
    std::string ten = docChuoi("Tên gói: ");
    if (loai == 1) {
        double gia = docTien("Giá 1 tháng (đ): ");
        int soThang = docSo("Số tháng: ");
        std::string moTa = docChuoiTuyChon("Mô tả (Enter để bỏ qua): ");
        dsGoi.push_back(GoiTap::goiThang(ma, ten, gia, soThang, moTa));
    } else if (loai == 2) {
        double gia = docTien("Giá 1 buổi (đ): ");
        int soBuoi = docSo("Số buổi: ");
        int han = docSo("Hạn sử dụng (số ngày): ");
        std::string moTa = docChuoiTuyChon("Mô tả (Enter để bỏ qua): ");
        dsGoi.push_back(GoiTap::goiBuoi(ma, ten, gia, soBuoi, han, moTa));
    } else {
        double gia = docTien("Giá 1 tháng (đ): ");
        int soThang = docSo("Số tháng: ");
        double phiPT = docTien("Phí PT mỗi tháng (đ): ");
        std::string moTa = docChuoiTuyChon("Mô tả (Enter để bỏ qua): ");
        dsGoi.push_back(GoiTap::goiVIP(ma, ten, gia, soThang, phiPT, moTa));
    }
    std::cout << "Đã thêm gói.\n";
}

static void suaGoiTap() {
    std::string ma = docChuoi("Mã gói cần sửa: ");
    int idx = timGoi(ma);
    if (idx < 0) {
        std::cout << "Không tìm thấy gói " << ma << "\n";
        return;
    }
    std::string ten = docChuoiTuyChon("Tên mới (Enter để giữ nguyên): ");
    double gia = docTienTuyChon("Giá mới (Enter để giữ nguyên): ");
    std::string moTa = docChuoiTuyChon("Mô tả mới (Enter để giữ nguyên): ");
    if (!ten.empty()) dsGoi[idx].setTenGoi(ten);
    if (gia > 0) dsGoi[idx].setGiaGoc(gia);
    if (!moTa.empty()) dsGoi[idx].setMoTa(moTa);
    std::cout << "Đã cập nhật gói (các đăng ký cũ giữ nguyên giá đã thanh toán).\n";
}

static void xoaGoiTap() {
    std::string ma = docChuoi("Mã gói cần xóa: ");
    int idx = timGoi(ma);
    if (idx < 0) {
        std::cout << "Không tìm thấy gói " << ma << "\n";
        return;
    }
    if (demDangKyConHanTheoGoi(ma) > 0) {
        std::cout << "Không thể xóa: vẫn còn hội viên đang dùng gói này.\n";
        return;
    }
    dsGoi.erase(dsGoi.begin() + idx);
    std::cout << "Đã xóa gói.\n";
}

static void timGoiTheoTen() {
    std::string k = TienIch::inThuong(docChuoi("Nhập từ khóa tên gói: "));
    std::vector<GoiTap> ketQua;
    for (size_t i = 0; i < dsGoi.size(); ++i) {
        if (TienIch::inThuong(dsGoi[i].getTenGoi()).find(k) != std::string::npos) {
            ketQua.push_back(dsGoi[i]);
        }
    }
    hienThiDanhSachGoi(ketQua);
}

// ===== Chức năng đăng ký gói =====
// Quy tắc: mỗi hội viên chỉ có 1 gói còn hạn tại một thời điểm
// (muốn kéo dài thì dùng gia hạn). Có thể đổi quy tắc này nếu đề yêu cầu khác.
static void dangKyGoi() {
    std::cout << "Danh sách hội viên:\n";
    for (std::map<std::string, std::string>::const_iterator it = hoiViens.begin();
         it != hoiViens.end(); ++it) {
        std::cout << "  " << it->first << " - " << it->second << "\n";
    }
    std::map<std::string, std::string>::const_iterator hv =
        hoiViens.find(TienIch::inHoa(docChuoi("Mã hội viên: ")));
    if (hv == hoiViens.end()) {
        throw std::invalid_argument("Không tìm thấy hội viên");
    }
    hienThiDanhSachGoi(dsGoi);
    int idx = timGoi(docChuoi("Mã gói muốn đăng ký: "));
    if (idx < 0) {
        throw std::invalid_argument("Không tìm thấy gói tập");
    }
    if (timDangKyConHan(hv->first) >= 0) {
        throw std::logic_error(
            "Hội viên đang có gói còn hạn. Hãy gia hạn hoặc hủy gói hiện tại trước");
    }
    char buf[16];
    std::snprintf(buf, sizeof(buf), "DK%03d", ++boDemMa);
    dsDangKy.push_back(DangKyGoi(buf, hv->first, hv->second, dsGoi[idx], TienIch::homNay()));
    std::cout << "Đăng ký thành công! Mã đăng ký: " << buf << "\n"
              << dsDangKy.back().toString() << "\n";
}

static void giaHan() {
    std::string ma = docChuoi("Mã đăng ký cần gia hạn: ");
    int idx = timDangKy(ma);
    if (idx < 0) throw std::invalid_argument("Không tìm thấy mã đăng ký " + ma);
    dsDangKy[idx].giaHan();
    std::cout << "Gia hạn thành công:\n" << dsDangKy[idx].toString() << "\n";
}

static void huyDangKy() {
    std::string ma = docChuoi("Mã đăng ký cần hủy: ");
    int idx = timDangKy(ma);
    if (idx < 0) throw std::invalid_argument("Không tìm thấy mã đăng ký " + ma);
    dsDangKy[idx].huy();
    std::cout << "Đã hủy:\n" << dsDangKy[idx].toString() << "\n";
}

static void sapHetHan() {
    int soNgay = docSo("Hiển thị gói hết hạn trong bao nhiêu ngày tới: ");
    std::vector<DangKyGoi> ketQua;
    for (size_t i = 0; i < dsDangKy.size(); ++i) {
        if (dsDangKy[i].conHan() && dsDangKy[i].soNgayConLai() <= soNgay) {
            ketQua.push_back(dsDangKy[i]);
        }
    }
    hienThiDanhSachDangKy(ketQua);
}

static void hienThiMenu() {
    std::cout << "\n===== QUẢN LÝ GÓI TẬP PHÒNG GYM =====\n"
              << "--- Gói tập ---\n"
              << "1. Xem danh sách gói     2. Thêm gói     3. Sửa gói\n"
              << "4. Xóa gói               5. Tìm gói theo tên\n"
              << "--- Đăng ký gói ---\n"
              << "6. Đăng ký gói cho hội viên   7. Gia hạn   8. Hủy đăng ký\n"
              << "9. Xem tất cả đăng ký         10. Gói sắp hết hạn   11. Doanh thu\n"
              << "0. Thoát\n";
}

static void xuLy(int chon) {
    switch (chon) {
        case 1: hienThiDanhSachGoi(dsGoi); break;
        case 2: themGoiTap(); break;
        case 3: suaGoiTap(); break;
        case 4: xoaGoiTap(); break;
        case 5: timGoiTheoTen(); break;
        case 6: dangKyGoi(); break;
        case 7: giaHan(); break;
        case 8: huyDangKy(); break;
        case 9: hienThiDanhSachDangKy(dsDangKy); break;
        case 10: sapHetHan(); break;
        case 11:
            std::cout << "Tổng doanh thu: " << TienIch::dinhDangTien(tongDoanhThu()) << "\n";
            break;
        case 0: break;
        default: std::cout << "Chức năng không hợp lệ.\n";
    }
}

static void khoiTaoDuLieuMau() {
    hoiViens["HV001"] = "Nguyễn Văn An";
    hoiViens["HV002"] = "Trần Thị Bình";
    hoiViens["HV003"] = "Lê Hoàng Cường";

    dsGoi.push_back(GoiTap::goiThang("GT01", "Gói 1 tháng", 300000, 1, "Tập không giới hạn trong 1 tháng"));
    dsGoi.push_back(GoiTap::goiThang("GT03", "Gói 3 tháng", 300000, 3, "Giảm 5% so với mua lẻ"));
    dsGoi.push_back(GoiTap::goiThang("GT12", "Gói 12 tháng", 300000, 12, "Giảm 15% so với mua lẻ"));
    dsGoi.push_back(GoiTap::goiBuoi("GB10", "Gói 10 buổi", 50000, 10, 60, "Dùng trong 60 ngày"));
    dsGoi.push_back(GoiTap::goiVIP("VIP06", "Gói VIP 6 tháng", 400000, 6, 200000, "Kèm huấn luyện viên riêng"));
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // hiển thị tiếng Việt có dấu trên Windows
    SetConsoleCP(CP_UTF8);
#endif
    khoiTaoDuLieuMau();
    int chon = -1;
    while (chon != 0) {
        hienThiMenu();
        chon = docSo("Chọn chức năng: ");
        try {
            xuLy(chon);
        } catch (const std::exception& e) {
            std::cout << "Lỗi: " << e.what() << "\n";
        }
    }
    std::cout << "Tạm biệt!\n";
    return 0;
}
