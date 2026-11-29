#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#include "TienIch.h"

// LỚP 1: GoiTap - một gói tập của phòng gym.
// Gộp 3 loại gói (theo tháng / theo buổi / VIP) vào MỘT lớp, phân biệt bằng enum Loai.
// Tạo đối tượng bằng 3 hàm static: goiThang(), goiBuoi(), goiVIP().
class GoiTap {
public:
    enum class Loai { THANG, BUOI, VIP };

private:
    std::string maGoi_;
    std::string tenGoi_;
    Loai loai_;
    double giaGoc_;     // giá 1 tháng (THANG, VIP) hoặc giá 1 buổi (BUOI)
    int soLuong_;       // số tháng (THANG, VIP) hoặc số buổi (BUOI)
    int thoiHan_;       // số ngày sử dụng kể từ ngày đăng ký
    double phiPT_;      // phí PT mỗi tháng (chỉ gói VIP, loại khác = 0)
    std::string moTa_;

    // Constructor để private: bắt buộc tạo qua 3 hàm static bên dưới
    GoiTap(const std::string& ma, const std::string& ten, Loai loai, double giaGoc,
           int soLuong, int thoiHan, double phiPT, const std::string& moTa)
        : loai_(loai), giaGoc_(1), soLuong_(soLuong), thoiHan_(thoiHan), phiPT_(phiPT) {
        std::string m = TienIch::trim(ma);
        if (m.empty()) {
            throw std::invalid_argument("Mã gói không được để trống");
        }
        if (soLuong <= 0) {
            throw std::invalid_argument(
                std::string(loai == Loai::BUOI ? "Số buổi" : "Số tháng") + " phải lớn hơn 0");
        }
        if (thoiHan <= 0) {
            throw std::invalid_argument("Thời hạn gói phải lớn hơn 0 ngày");
        }
        if (phiPT < 0) {
            throw std::invalid_argument("Phí PT không được âm");
        }
        maGoi_ = TienIch::inHoa(m);
        setTenGoi(ten);
        setGiaGoc(giaGoc);
        setMoTa(moTa);
    }

public:
    // ===== Hàm tạo đối tượng theo từng loại gói =====
    // Gói theo tháng: giaMotThang là giá 1 tháng; thời hạn = soThang * 30 ngày
    static GoiTap goiThang(const std::string& ma, const std::string& ten, double giaMotThang,
                           int soThang, const std::string& moTa) {
        return GoiTap(ma, ten, Loai::THANG, giaMotThang, soThang, soThang * 30, 0, moTa);
    }

    // Gói theo buổi: giaMotBuoi là giá 1 buổi; có hạn sử dụng riêng (số ngày)
    static GoiTap goiBuoi(const std::string& ma, const std::string& ten, double giaMotBuoi,
                          int soBuoi, int hanSuDungNgay, const std::string& moTa) {
        return GoiTap(ma, ten, Loai::BUOI, giaMotBuoi, soBuoi, hanSuDungNgay, 0, moTa);
    }

    // Gói VIP: như gói tháng + phí huấn luyện viên riêng (PT) mỗi tháng
    static GoiTap goiVIP(const std::string& ma, const std::string& ten, double giaMotThang,
                         int soThang, double phiPTMoiThang, const std::string& moTa) {
        return GoiTap(ma, ten, Loai::VIP, giaMotThang, soThang, soThang * 30, phiPTMoiThang, moTa);
    }

    // ===== Getter / Setter (đóng gói: kiểm tra dữ liệu trước khi gán) =====
    const std::string& getMaGoi() const { return maGoi_; }
    const std::string& getTenGoi() const { return tenGoi_; }
    Loai getLoai() const { return loai_; }
    double getGiaGoc() const { return giaGoc_; }
    int getSoLuong() const { return soLuong_; }
    int getThoiHan() const { return thoiHan_; }
    double getPhiPT() const { return phiPT_; }
    const std::string& getMoTa() const { return moTa_; }

    void setTenGoi(const std::string& ten) {
        std::string t = TienIch::trim(ten);
        if (t.empty()) {
            throw std::invalid_argument("Tên gói không được để trống");
        }
        tenGoi_ = t;
    }

    void setGiaGoc(double gia) {
        if (gia <= 0) {
            throw std::invalid_argument("Giá phải lớn hơn 0");
        }
        giaGoc_ = gia;
    }

    void setMoTa(const std::string& moTa) { moTa_ = TienIch::trim(moTa); }

    // ===== Nghiệp vụ =====
    // Gói tháng / VIP: 12 tháng giảm 15%, 6 tháng giảm 10%, 3 tháng giảm 5%. Gói buổi: không giảm.
    double tyLeGiamGia() const {
        if (loai_ == Loai::BUOI) return 0;
        if (soLuong_ >= 12) return 0.15;
        if (soLuong_ >= 6) return 0.10;
        if (soLuong_ >= 3) return 0.05;
        return 0;
    }

    // Tổng tiền khách phải trả cho gói này
    double tinhGia() const {
        switch (loai_) {
            case Loai::BUOI:
                return giaGoc_ * soLuong_;
            case Loai::VIP:
                return giaGoc_ * soLuong_ * (1 - tyLeGiamGia()) + phiPT_ * soLuong_;
            case Loai::THANG:
            default:
                return giaGoc_ * soLuong_ * (1 - tyLeGiamGia());
        }
    }

    std::string tenLoai() const {
        switch (loai_) {
            case Loai::BUOI: return "Theo buổi";
            case Loai::VIP: return "VIP (có PT)";
            case Loai::THANG:
            default: return "Theo tháng";
        }
    }

    std::string toString() const {
        return TienIch::canTrai(maGoi_, 6) + " | " +
               TienIch::canTrai(tenLoai(), 11) + " | " +
               TienIch::canTrai(tenGoi_, 20) + " | " +
               TienIch::canPhai(std::to_string(thoiHan_) + " ngày", 9) + " | " +
               TienIch::canPhai(TienIch::dinhDangTien(tinhGia()), 14);
    }

    void hienThiThongTin() const {
        std::cout << toString() << "\n";
        if (!moTa_.empty()) {
            std::cout << "    Mô tả: " << moTa_ << "\n";
        }
    }
};
