#ifndef NVPT_H
#define NVPT_H
#include "NhanVien.h"

// TODO (TV3): Ke thua public NhanVien, them thuoc tinh private (soGioLam, donGiaGio),
// kiem tra du lieu hop le trong constructor/setter, va override tinhLuong(), getLoaiNV(), hienThi().
#ifndef NVPT_H
#define NVPT_H

#include "NhanVien.h"

class NhanVienPartTime : public NhanVien
{
private:
    double soGioLam;
    double donGiaGio;

public:
    NhanVienPartTime(const std::string& maNV,
                     const std::string& hoTen,
                     const std::string& phongBan,
                     double soGioLam,
                     double donGiaGio);

    double getSoGioLam() const;
    double getDonGiaGio() const;

    bool setSoGioLam(double gio);
    bool setDonGiaGio(double donGia);

    double tinhLuong() const override;
    std::string getLoaiNV() const override;
    void hienThi() const override;
};

#endif
#endif // NVPT_H
