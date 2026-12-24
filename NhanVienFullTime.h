#ifndef NVFT_H
#define NVFT_H

#include "NhanVien.h"

class NhanVienFullTime : public NhanVien {
private:
    // Rieng cua tung nhan vien
    double luongCoBan; // Luong mot thang neu lam du cong
    double phuCap;
    int soNgayNghi;
    double gioTangCa;

    // Quy dinh chung cho moi nhan vien Full-Time
    static int ngayCongChuan;
    static int nghiToiDa;
    static double tienChuyenCan;
    static double tienComMotNgay;
    static double tienTangCaMotGio;

public:
    NhanVienFullTime(const std::string& ma, const std::string& ten, const std::string& pb,
                     double luongCoBan, double phuCap, int soNgayNghi);

    // Cap nhat tung nhan vien
    bool capNhatLuong(double luongMoi, double phuCapMoi);
    bool capNhatChamCong(int soNgay, double soGio);

    // Doi quy dinh chung
    static int demNgayCong(int thang, int nam);
    static bool setThangTinhLuong(int thang, int nam);
    static bool setChuyenCan(int soNgayToiDa, double soTien);
    static bool setDonGia(double tienCom, double tienTangCa);
    static int getNgayCongChuan();

    double getLuongCoBan() const;
    double getPhuCap() const;
    int getSoNgayNghi() const;
    double getGioTangCa() const;

    // Cac khoan tao nen luong
    int tinhSoNgayLam() const;
    double tinhLuongTheoCong() const;
    double tinhTienTangCa() const;
    double tinhTienCom() const;
    double tinhChuyenCan() const;

    double tinhLuong() const override;
    std::string getLoaiNV() const override;
    void hienThi() const override;
};

#endif
