#ifndef NVKD_H
#define NVKD_H
#include "NhanVien.h"

#pragma once
#include <string>

class NhanVienKinhDoanh : public NhanVien
{
private:
    double luongCoBan;
    double doanhSo;
    double phanTramHoaHong;

public:
    NhanVienKinhDoanh(const std::string &maNV,
                      const std::string &hoTen,
                      const std::string &phongBan,
                      double luongCoBan,
                      double doanhSo,
                      double phanTramHoaHong);

    // Getter (const)
    double getLuongCoBan() const;
    double getDoanhSo() const;
    double getPhanTramHoaHong() const;

    // Setter kiểm tra hợp lệ (YC1)
    bool setLuongCoBan(double luongMoi);
    bool setDoanhSo(double doanhSoMoi);
    bool setPhanTramHoaHong(double phanTramMoi);

    //override các hàm ảo từ NhanVien
    double tinhLuong() const override;
    std::string getLoaiNV() const override;
    void hienThi() const override;
};

// TODO (TV4): Ke thua public NhanVien, them thuoc tinh private (luongCoBan, doanhSo, phanTramHoaHong),
// kiem tra du lieu hop le trong constructor/setter, va override tinhLuong(), getLoaiNV(), hienThi().

#endif // NVKD_H
