#ifndef QUANLYHOADONTHANHTOANDOANHTHU_H
#define QUANLYHOADONTHANHTOANDOANHTHU_H

#include "HoaDon.h"
#include <string>
#include <vector>

class QuanLyHoaDonThanhToanDoanhThu {
private:
    std::vector<HoaDon> danhSachHoaDon;
    std::string tenTepDuLieu;

    int timIndexHoaDon(const std::string& maHD) const;

public:
    QuanLyHoaDonThanhToanDoanhThu(const std::string& tenTep = "");
    ~QuanLyHoaDonThanhToanDoanhThu();

    bool themHoaDon(const HoaDon& hd);
    HoaDon* timHoaDon(const std::string& maHD);

    void hienThiTatCaHoaDon() const;
    void hienThiHoaDonTheoHoiVien(const std::string& maHV) const;

    bool thanhToanHoaDon(const std::string& maHD,
                         PhuongThucThanhToan pt,
                         const std::string& ngayTT,
                         double tienKhachDua = -1.0);

    bool huyHoaDon(const std::string& maHD);

    double tinhTongDoanhThu() const;
    double tinhDoanhThuTheoPhuongThuc(PhuongThucThanhToan pt) const;
    double tinhDoanhThuTheoThang(const std::string& namThang) const;
    double tinhTongCongNo() const;

    void inBaoCaoDoanhThu() const;
    void luuRaFile() const;
    void taiTuFile();
    int goiYSoHoaDonTiepTheo() const;
};

#endif
