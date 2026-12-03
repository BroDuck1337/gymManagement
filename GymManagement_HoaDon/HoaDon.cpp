#include "HoaDon.h"

#include <algorithm>
#include <iomanip>
#include <iostream>

HoaDon::HoaDon(const std::string& maHD,
               const std::string& maHV,
               const std::string& maGT,
               const std::string& ngayLapHD,
               double tienGoc,
               double tienGiam,
               TrangThaiHoaDon trangThaiBanDau,
               PhuongThucThanhToan phuongThucBanDau,
               const std::string& ngayThanhToanBanDau)
    : maHoaDon(maHD),
      maHoiVien(maHV),
      maGoiTap(maGT),
      ngayLap(ngayLapHD),
      ngayThanhToan(""),
      soTienGoc(std::max(0.0, tienGoc)),
      giamGia(0.0),
      trangThai(TrangThaiHoaDon::CHUA_THANH_TOAN),
      phuongThuc(PhuongThucThanhToan::CHUA_CO) {
    apDungGiamGia(tienGiam);

    if (trangThaiBanDau == TrangThaiHoaDon::DA_THANH_TOAN) {
        trangThai = TrangThaiHoaDon::DA_THANH_TOAN;
        phuongThuc = phuongThucBanDau;
        ngayThanhToan = ngayThanhToanBanDau;
    } else if (trangThaiBanDau == TrangThaiHoaDon::DA_HUY) {
        trangThai = TrangThaiHoaDon::DA_HUY;
    }
}

std::string HoaDon::getMaHoaDon() const { return maHoaDon; }
std::string HoaDon::getMaHoiVien() const { return maHoiVien; }
std::string HoaDon::getMaGoiTap() const { return maGoiTap; }
std::string HoaDon::getNgayLap() const { return ngayLap; }
std::string HoaDon::getNgayThanhToan() const { return ngayThanhToan; }
double HoaDon::getSoTienGoc() const { return soTienGoc; }
double HoaDon::getGiamGia() const { return giamGia; }
TrangThaiHoaDon HoaDon::getTrangThai() const { return trangThai; }
PhuongThucThanhToan HoaDon::getPhuongThuc() const { return phuongThuc; }

double HoaDon::getThanhTien() const {
    double thanhTien = soTienGoc - giamGia;
    return thanhTien > 0.0 ? thanhTien : 0.0;
}

void HoaDon::apDungGiamGia(double soTien) {
    if (trangThai != TrangThaiHoaDon::CHUA_THANH_TOAN) return;
    if (soTien < 0.0) soTien = 0.0;
    if (soTien > soTienGoc) soTien = soTienGoc;
    giamGia = soTien;
}

bool HoaDon::thanhToan(PhuongThucThanhToan pt, const std::string& ngayTT) {
    if (trangThai != TrangThaiHoaDon::CHUA_THANH_TOAN) return false;
    if (pt == PhuongThucThanhToan::CHUA_CO || ngayTT.empty()) return false;

    phuongThuc = pt;
    ngayThanhToan = ngayTT;
    trangThai = TrangThaiHoaDon::DA_THANH_TOAN;
    return true;
}

bool HoaDon::huyHoaDon() {
    if (trangThai == TrangThaiHoaDon::DA_THANH_TOAN) return false;
    trangThai = TrangThaiHoaDon::DA_HUY;
    return true;
}

void HoaDon::hienThiThongTin() const {
    std::cout << "--------------------------------------------------\n";
    std::cout << "Ma hoa don     : " << maHoaDon << "\n";
    std::cout << "Ma hoi vien    : " << maHoiVien << "\n";
    std::cout << "Ma goi tap     : " << maGoiTap << "\n";
    std::cout << "Ngay lap       : " << ngayLap << "\n";
    std::cout << std::fixed << std::setprecision(0);
    std::cout << "So tien goc    : " << soTienGoc << " VND\n";
    std::cout << "Giam gia       : " << giamGia << " VND\n";
    std::cout << "Thanh tien     : " << getThanhTien() << " VND\n";
    std::cout << "Trang thai     : " << trangThaiToString(trangThai) << "\n";
    std::cout << "Phuong thuc    : " << phuongThucToString(phuongThuc) << "\n";
    if (!ngayThanhToan.empty()) {
        std::cout << "Ngay thanh toan: " << ngayThanhToan << "\n";
    }
}

std::string HoaDon::trangThaiToString(TrangThaiHoaDon tt) {
    switch (tt) {
        case TrangThaiHoaDon::CHUA_THANH_TOAN: return "Chua thanh toan";
        case TrangThaiHoaDon::DA_THANH_TOAN:   return "Da thanh toan";
        case TrangThaiHoaDon::DA_HUY:          return "Da huy";
        default:                               return "Khong xac dinh";
    }
}

std::string HoaDon::phuongThucToString(PhuongThucThanhToan pt) {
    switch (pt) {
        case PhuongThucThanhToan::TIEN_MAT:     return "Tien mat";
        case PhuongThucThanhToan::CHUYEN_KHOAN: return "Chuyen khoan";
        case PhuongThucThanhToan::THE:          return "The";
        default:                                return "Chua co";
    }
}
