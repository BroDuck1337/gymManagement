#include "QuanLyHoaDonThanhToanDoanhThu.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

std::string trangThaiToStorageString(TrangThaiHoaDon tt) {
    switch (tt) {
        case TrangThaiHoaDon::CHUA_THANH_TOAN: return "CHUA_THANH_TOAN";
        case TrangThaiHoaDon::DA_THANH_TOAN: return "DA_THANH_TOAN";
        case TrangThaiHoaDon::DA_HUY: return "DA_HUY";
        default: return "";
    }
}

bool parseTrangThai(const std::string& text, TrangThaiHoaDon& tt) {
    if (text == "CHUA_THANH_TOAN") {
        tt = TrangThaiHoaDon::CHUA_THANH_TOAN;
        return true;
    }
    if (text == "DA_THANH_TOAN") {
        tt = TrangThaiHoaDon::DA_THANH_TOAN;
        return true;
    }
    if (text == "DA_HUY") {
        tt = TrangThaiHoaDon::DA_HUY;
        return true;
    }
    return false;
}

std::string phuongThucToStorageString(PhuongThucThanhToan pt) {
    switch (pt) {
        case PhuongThucThanhToan::CHUA_CO: return "CHUA_CO";
        case PhuongThucThanhToan::TIEN_MAT: return "TIEN_MAT";
        case PhuongThucThanhToan::CHUYEN_KHOAN: return "CHUYEN_KHOAN";
        case PhuongThucThanhToan::THE: return "THE";
        default: return "";
    }
}

bool parsePhuongThuc(const std::string& text, PhuongThucThanhToan& pt) {
    if (text == "CHUA_CO") {
        pt = PhuongThucThanhToan::CHUA_CO;
        return true;
    }
    if (text == "TIEN_MAT") {
        pt = PhuongThucThanhToan::TIEN_MAT;
        return true;
    }
    if (text == "CHUYEN_KHOAN") {
        pt = PhuongThucThanhToan::CHUYEN_KHOAN;
        return true;
    }
    if (text == "THE") {
        pt = PhuongThucThanhToan::THE;
        return true;
    }
    return false;
}

bool parseDoubleValue(const std::string& text, double& value) {
    std::stringstream ss(text);
    ss >> value;
    return !ss.fail() && ss.eof();
}

bool parseInvoiceNumber(const std::string& maHoaDon, int& number) {
    if (maHoaDon.size() < 3 || maHoaDon.substr(0, 2) != "HD") {
        return false;
    }

    std::stringstream ss(maHoaDon.substr(2));
    ss >> number;
    return !ss.fail() && ss.eof();
}

} // namespace

QuanLyHoaDonThanhToanDoanhThu::QuanLyHoaDonThanhToanDoanhThu(const std::string& tenTep)
    : tenTepDuLieu(tenTep) {
    taiTuFile();
}

QuanLyHoaDonThanhToanDoanhThu::~QuanLyHoaDonThanhToanDoanhThu() {
    luuRaFile();
}

int QuanLyHoaDonThanhToanDoanhThu::timIndexHoaDon(const std::string& maHD) const {
    for (size_t i = 0; i < danhSachHoaDon.size(); ++i) {
        if (danhSachHoaDon[i].getMaHoaDon() == maHD) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool QuanLyHoaDonThanhToanDoanhThu::themHoaDon(const HoaDon& hd) {
    if (timIndexHoaDon(hd.getMaHoaDon()) != -1) return false;
    danhSachHoaDon.push_back(hd);
    return true;
}

HoaDon* QuanLyHoaDonThanhToanDoanhThu::timHoaDon(const std::string& maHD) {
    int idx = timIndexHoaDon(maHD);
    return (idx == -1) ? nullptr : &danhSachHoaDon[idx];
}

void QuanLyHoaDonThanhToanDoanhThu::hienThiTatCaHoaDon() const {
    if (danhSachHoaDon.empty()) {
        std::cout << "Chua co hoa don nao.\n";
        return;
    }

    for (const auto& hd : danhSachHoaDon) {
        hd.hienThiThongTin();
    }
}

void QuanLyHoaDonThanhToanDoanhThu::hienThiHoaDonTheoHoiVien(const std::string& maHV) const {
    bool timThay = false;

    for (const auto& hd : danhSachHoaDon) {
        if (hd.getMaHoiVien() == maHV) {
            hd.hienThiThongTin();
            timThay = true;
        }
    }

    if (!timThay) {
        std::cout << "Khong tim thay hoa don cua hoi vien " << maHV << ".\n";
    }
}

bool QuanLyHoaDonThanhToanDoanhThu::thanhToanHoaDon(
    const std::string& maHD,
    PhuongThucThanhToan pt,
    const std::string& ngayTT,
    double tienKhachDua) {

    HoaDon* hd = timHoaDon(maHD);
    if (!hd) {
        std::cout << "[Loi] Khong tim thay hoa don: " << maHD << "\n";
        return false;
    }

    if (hd->getTrangThai() != TrangThaiHoaDon::CHUA_THANH_TOAN) {
        std::cout << "[Loi] Hoa don " << maHD << " hien dang o trang thai: "
                  << HoaDon::trangThaiToString(hd->getTrangThai()) << "\n";
        return false;
    }

    double canTra = hd->getThanhTien();
    if (pt == PhuongThucThanhToan::TIEN_MAT && tienKhachDua >= 0.0) {
        if (tienKhachDua < canTra) {
            std::cout << "[Loi] Tien khach dua thap hon so tien can tra ("
                      << std::fixed << std::setprecision(0) << canTra << " VND).\n";
            return false;
        }

        std::cout << "Tien thua tra khach: " << std::fixed << std::setprecision(0)
                  << (tienKhachDua - canTra) << " VND\n";
    }

    if (!hd->thanhToan(pt, ngayTT)) {
        std::cout << "[Loi] Khong the thanh toan hoa don " << maHD << "\n";
        return false;
    }

    std::cout << "[Thanh cong] Da thanh toan hoa don " << maHD
              << " qua " << HoaDon::phuongThucToString(pt) << ".\n";
    return true;
}

bool QuanLyHoaDonThanhToanDoanhThu::huyHoaDon(const std::string& maHD) {
    HoaDon* hd = timHoaDon(maHD);
    if (!hd) return false;
    return hd->huyHoaDon();
}

double QuanLyHoaDonThanhToanDoanhThu::tinhTongDoanhThu() const {
    double tong = 0.0;
    for (const auto& hd : danhSachHoaDon) {
        if (hd.getTrangThai() == TrangThaiHoaDon::DA_THANH_TOAN) {
            tong += hd.getThanhTien();
        }
    }
    return tong;
}

double QuanLyHoaDonThanhToanDoanhThu::tinhDoanhThuTheoPhuongThuc(
    PhuongThucThanhToan pt) const {
    double tong = 0.0;
    for (const auto& hd : danhSachHoaDon) {
        if (hd.getTrangThai() == TrangThaiHoaDon::DA_THANH_TOAN &&
            hd.getPhuongThuc() == pt) {
            tong += hd.getThanhTien();
        }
    }
    return tong;
}

double QuanLyHoaDonThanhToanDoanhThu::tinhDoanhThuTheoThang(
    const std::string& namThang) const {
    if (namThang.size() < 7) return 0.0;

    double tong = 0.0;
    for (const auto& hd : danhSachHoaDon) {
        if (hd.getTrangThai() == TrangThaiHoaDon::DA_THANH_TOAN &&
            hd.getNgayThanhToan().substr(0, 7) == namThang.substr(0, 7)) {
            tong += hd.getThanhTien();
        }
    }
    return tong;
}

double QuanLyHoaDonThanhToanDoanhThu::tinhTongCongNo() const {
    double congNo = 0.0;
    for (const auto& hd : danhSachHoaDon) {
        if (hd.getTrangThai() == TrangThaiHoaDon::CHUA_THANH_TOAN) {
            congNo += hd.getThanhTien();
        }
    }
    return congNo;
}

void QuanLyHoaDonThanhToanDoanhThu::inBaoCaoDoanhThu() const {
    std::cout << "\n================ BAO CAO DOANH THU ================\n";
    std::cout << std::fixed << std::setprecision(0);
    std::cout << "Tong doanh thu thuc te : " << tinhTongDoanhThu() << " VND\n";
    std::cout << "  - Tien mat           : "
              << tinhDoanhThuTheoPhuongThuc(PhuongThucThanhToan::TIEN_MAT) << " VND\n";
    std::cout << "  - Chuyen khoan       : "
              << tinhDoanhThuTheoPhuongThuc(PhuongThucThanhToan::CHUYEN_KHOAN) << " VND\n";
    std::cout << "  - The                : "
              << tinhDoanhThuTheoPhuongThuc(PhuongThucThanhToan::THE) << " VND\n";
    std::cout << "Tong cong no chua thu  : " << tinhTongCongNo() << " VND\n";
    std::cout << "===================================================\n";
}

void QuanLyHoaDonThanhToanDoanhThu::luuRaFile() const {
    if (tenTepDuLieu.empty()) {
        return;
    }

    std::ofstream out(tenTepDuLieu.c_str());
    if (!out.is_open()) {
        return;
    }

    out << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < danhSachHoaDon.size(); ++i) {
        const HoaDon& hd = danhSachHoaDon[i];
        out << hd.getMaHoaDon() << ';'
            << hd.getMaHoiVien() << ';'
            << hd.getMaGoiTap() << ';'
            << hd.getNgayLap() << ';'
            << hd.getSoTienGoc() << ';'
            << hd.getGiamGia() << ';'
            << trangThaiToStorageString(hd.getTrangThai()) << ';'
            << phuongThucToStorageString(hd.getPhuongThuc()) << ';'
            << hd.getNgayThanhToan() << '\n';
    }
}

void QuanLyHoaDonThanhToanDoanhThu::taiTuFile() {
    danhSachHoaDon.clear();
    if (tenTepDuLieu.empty()) {
        return;
    }

    std::ifstream in(tenTepDuLieu.c_str());
    if (!in.is_open()) {
        return;
    }

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string maHD;
        std::string maHV;
        std::string maGT;
        std::string ngayLap;
        std::string tienGocText;
        std::string giamGiaText;
        std::string trangThaiText;
        std::string phuongThucText;
        std::string ngayThanhToan;

        if (!std::getline(ss, maHD, ';') ||
            !std::getline(ss, maHV, ';') ||
            !std::getline(ss, maGT, ';') ||
            !std::getline(ss, ngayLap, ';') ||
            !std::getline(ss, tienGocText, ';') ||
            !std::getline(ss, giamGiaText, ';') ||
            !std::getline(ss, trangThaiText, ';') ||
            !std::getline(ss, phuongThucText, ';') ||
            !std::getline(ss, ngayThanhToan)) {
            std::cerr << "[Canh bao] Bo qua dong hoa don khong hop le: " << line << "\n";
            continue;
        }

        double tienGoc = 0.0;
        double giamGia = 0.0;
        TrangThaiHoaDon trangThai;
        PhuongThucThanhToan phuongThuc;
        if (!parseDoubleValue(tienGocText, tienGoc) ||
            !parseDoubleValue(giamGiaText, giamGia) ||
            !parseTrangThai(trangThaiText, trangThai) ||
            !parsePhuongThuc(phuongThucText, phuongThuc)) {
            std::cerr << "[Canh bao] Bo qua dong hoa don khong hop le: " << line << "\n";
            continue;
        }

        if (trangThai == TrangThaiHoaDon::DA_THANH_TOAN &&
            (phuongThuc == PhuongThucThanhToan::CHUA_CO || ngayThanhToan.empty())) {
            std::cerr << "[Canh bao] Bo qua dong hoa don thieu thong tin thanh toan: "
                      << line << "\n";
            continue;
        }

        if (trangThai != TrangThaiHoaDon::DA_THANH_TOAN) {
            phuongThuc = PhuongThucThanhToan::CHUA_CO;
            ngayThanhToan.clear();
        }

        danhSachHoaDon.push_back(HoaDon(maHD,
                                        maHV,
                                        maGT,
                                        ngayLap,
                                        tienGoc,
                                        giamGia,
                                        trangThai,
                                        phuongThuc,
                                        ngayThanhToan));
    }
}

int QuanLyHoaDonThanhToanDoanhThu::goiYSoHoaDonTiepTheo() const {
    int maxNumber = 0;
    for (size_t i = 0; i < danhSachHoaDon.size(); ++i) {
        int currentNumber = 0;
        if (parseInvoiceNumber(danhSachHoaDon[i].getMaHoaDon(), currentNumber) &&
            currentNumber > maxNumber) {
            maxNumber = currentNumber;
        }
    }
    return maxNumber + 1;
}
