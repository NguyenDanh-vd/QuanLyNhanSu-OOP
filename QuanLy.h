// === TV5: Lop QuanLy ===
#ifndef QUANLY_H
#define QUANLY_H

#include "NhanVien.h"
#include <string>

class QuanLy : public NhanVien {
private:
    double luongCoBan;
    double phuCapChucVu;
    double thuongKPI;

public:
    QuanLy(const std::string& maNV,
        const std::string& hoTen,
        const std::string& phongBan,
        double luongCoBan,
        double phuCapChucVu,
        double thuongKPI);

    // Getter phuc vu luu file CSV va truy xuat thong tin
    double getLuongCoBan() const;
    double getPhuCapChucVu() const;
    double getThuongKPI() const;

    // Setter co kiem tra du lieu hop le (> 0)
    void setLuongCoBan(double val);
    void setPhuCapChucVu(double val);
    void setThuongKPI(double val);

    // Ghi de cac ham ao tu lop co so NhanVien (da hinh)
    double tinhLuong() const override;
    std::string getLoaiNV() const override;
    void hienThi() const override;
    std::string toCSV() const override;
};

#endif // QUANLY_H
