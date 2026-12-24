#ifndef NVFT_H
#define NVFT_H

#include "NhanVien.h"

class NhanVienFullTime : public NhanVien {
private:
    double luongCoBan;
    double phuCap;
    int soNgayNghi;

public:
    static const int NGAY_CONG_CHUAN = 26;

    NhanVienFullTime(const std::string& ma, const std::string& ten,
                     const std::string& pb, double luongCoBan, double phuCap, int soNgayNghi);

    double getLuongCoBan() const;
    double getPhuCap() const;
    int getSoNgayNghi() const;

    bool setLuongCoBan(double luong);
    bool setPhuCap(double phuCapMoi);
    bool setSoNgayNghi(int soNgay);

    double tinhKhauTru() const;
    double tinhLuong() const override;
    std::string getLoaiNV() const override;
    void hienThi() const override;
};

#endif
