#pragma once
#include <stdexcept>
#include <string>
#include "GoiTap.h"
#include "TienIch.h"

// LỚP 2: DangKyGoi - một lượt đăng ký gói tập của hội viên.
// Quan hệ giữa 2 lớp là "có một" (composition): DangKyGoi chứa một đối tượng GoiTap.
// DangKyGoi lưu BẢN SAO của gói tại thời điểm đăng ký, nên sau này sửa giá/tên gói
// cũng không làm thay đổi các đăng ký cũ (giống hóa đơn).
// Hội viên chỉ lưu mã + tên (không phụ thuộc lớp HoiVien của bạn khác trong nhóm).
class DangKyGoi {
public:
    enum class TrangThai { HOAT_DONG, DA_HUY };

private:
    std::string maDangKy_;
    std::string maHoiVien_;
    std::string tenHoiVien_;
    GoiTap goiTap_;
    long long ngayDangKy_;    // số ngày kể từ 01/01/1970
    long long ngayHetHan_;
    TrangThai trangThai_;
    double tongDaThanhToan_;

public:
    DangKyGoi(const std::string& maDangKy, const std::string& maHoiVien,
              const std::string& tenHoiVien, const GoiTap& goiTap, long long ngayDangKy)
        : maDangKy_(maDangKy), maHoiVien_(maHoiVien), tenHoiVien_(tenHoiVien),
          goiTap_(goiTap), ngayDangKy_(ngayDangKy),
          ngayHetHan_(ngayDangKy + goiTap.getThoiHan()),
          trangThai_(TrangThai::HOAT_DONG), tongDaThanhToan_(goiTap.tinhGia()) {
        if (maHoiVien.empty()) {
            throw std::invalid_argument("Mã hội viên không được để trống");
        }
    }

    const std::string& getMaDangKy() const { return maDangKy_; }
    const std::string& getMaHoiVien() const { return maHoiVien_; }
    const std::string& getTenHoiVien() const { return tenHoiVien_; }
    const GoiTap& getGoiTap() const { return goiTap_; }
    TrangThai getTrangThai() const { return trangThai_; }
    double getTongDaThanhToan() const { return tongDaThanhToan_; }

    // Còn hạn = chưa bị hủy và chưa quá ngày hết hạn
    bool conHan() const {
        return trangThai_ == TrangThai::HOAT_DONG && TienIch::homNay() <= ngayHetHan_;
    }

    long long soNgayConLai() const {
        long long n = ngayHetHan_ - TienIch::homNay();
        return n > 0 ? n : 0;
    }

    // Gia hạn thêm một chu kỳ của gói (theo giá gói lúc đăng ký).
    // Nếu còn hạn: cộng nối tiếp từ ngày hết hạn cũ; nếu đã hết hạn: tính từ hôm nay.
    void giaHan() {
        if (trangThai_ == TrangThai::DA_HUY) {
            throw std::logic_error("Đăng ký đã bị hủy, không thể gia hạn");
        }
        long long homNay = TienIch::homNay();
        long long moc = (ngayHetHan_ > homNay) ? ngayHetHan_ : homNay;
        ngayHetHan_ = moc + goiTap_.getThoiHan();
        tongDaThanhToan_ += goiTap_.tinhGia();
    }

    void huy() {
        if (trangThai_ == TrangThai::DA_HUY) {
            throw std::logic_error("Đăng ký này đã được hủy trước đó");
        }
        trangThai_ = TrangThai::DA_HUY;
    }

    std::string nhanTrangThai() const {
        if (trangThai_ == TrangThai::DA_HUY) return "Đã hủy";
        return conHan() ? "Còn hạn" : "Hết hạn";
    }

    std::string toString() const {
        return TienIch::canTrai(maDangKy_, 6) + " | " +
               TienIch::canTrai(maHoiVien_ + " - " + tenHoiVien_, 25) + " | " +
               TienIch::canTrai(goiTap_.getTenGoi(), 18) + " | " +
               TienIch::dinhDangNgay(ngayDangKy_) + " -> " + TienIch::dinhDangNgay(ngayHetHan_) +
               " | " + TienIch::canTrai(nhanTrangThai(), 8) + " | " +
               TienIch::canPhai(TienIch::dinhDangTien(tongDaThanhToan_), 14);
    }
};
