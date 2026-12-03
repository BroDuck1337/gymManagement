#ifndef HOADON_H
#define HOADON_H

#include <string>

enum class TrangThaiHoaDon {
    CHUA_THANH_TOAN,
    DA_THANH_TOAN,
    DA_HUY
};

enum class PhuongThucThanhToan {
    CHUA_CO,
    TIEN_MAT,
    CHUYEN_KHOAN,
    THE
};

class HoaDon {
private:
    std::string maHoaDon;
    std::string maHoiVien;
    std::string maGoiTap;
    std::string ngayLap;        // YYYY-MM-DD
    std::string ngayThanhToan;  // YYYY-MM-DD hoặc rỗng
    double soTienGoc;
    double giamGia;
    TrangThaiHoaDon trangThai;
    PhuongThucThanhToan phuongThuc;

public:
    HoaDon(const std::string& maHD,
           const std::string& maHV,
           const std::string& maGT,
           const std::string& ngayLapHD,
           double tienGoc,
           double tienGiam = 0.0,
           TrangThaiHoaDon trangThaiBanDau = TrangThaiHoaDon::CHUA_THANH_TOAN,
           PhuongThucThanhToan phuongThucBanDau = PhuongThucThanhToan::CHUA_CO,
           const std::string& ngayThanhToanBanDau = "");

    std::string getMaHoaDon() const;
    std::string getMaHoiVien() const;
    std::string getMaGoiTap() const;
    std::string getNgayLap() const;
    std::string getNgayThanhToan() const;
    double getSoTienGoc() const;
    double getGiamGia() const;
    TrangThaiHoaDon getTrangThai() const;
    PhuongThucThanhToan getPhuongThuc() const;

    double getThanhTien() const;
    void apDungGiamGia(double soTien);
    bool thanhToan(PhuongThucThanhToan pt, const std::string& ngayTT);
    bool huyHoaDon();
    void hienThiThongTin() const;

    static std::string trangThaiToString(TrangThaiHoaDon tt);
    static std::string phuongThucToString(PhuongThucThanhToan pt);
};

#endif
