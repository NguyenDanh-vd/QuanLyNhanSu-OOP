#include "NhanVienFullTime.h"
#include <iomanip>
#include <stdexcept>

NhanVienFullTime::NhanVienFullTime(const std::string& ma, const std::string& ten,
                                   const std::string& pb, double luongCoBan,
                                   double phuCap, int soNgayNghi)
    : NhanVien(ma, ten, pb), luongCoBan(0), phuCap(0), soNgayNghi(0) {
    if (!setLuongCoBan(luongCoBan)) throw std::invalid_argument("Luong co ban phai > 0");
    if (!setPhuCap(phuCap)) throw std::invalid_argument("Phu cap phai >= 0");
    if (!setSoNgayNghi(soNgayNghi)) throw std::invalid_argument("So ngay nghi phai tu 0 den 26");
}

double NhanVienFullTime::getLuongCoBan() const { return luongCoBan; }
double NhanVienFullTime::getPhuCap() const { return phuCap; }
int NhanVienFullTime::getSoNgayNghi() const { return soNgayNghi; }

bool NhanVienFullTime::setLuongCoBan(double luong) {
    if (luong <= 0) return false;
    luongCoBan = luong;
    return true;
}

bool NhanVienFullTime::setPhuCap(double phuCapMoi) {
    if (phuCapMoi < 0) return false;
    phuCap = phuCapMoi;
    return true;
}

bool NhanVienFullTime::setSoNgayNghi(int soNgay) {
    if (soNgay < 0 || soNgay > NGAY_CONG_CHUAN) return false;
    soNgayNghi = soNgay;
    return true;
}

// Khau tru = luong 1 ngay x so ngay nghi
double NhanVienFullTime::tinhKhauTru() const {
    return luongCoBan / NGAY_CONG_CHUAN * soNgayNghi;
}

double NhanVienFullTime::tinhLuong() const {
    return luongCoBan + phuCap - tinhKhauTru();
}

std::string NhanVienFullTime::getLoaiNV() const { return "Full-Time"; }

void NhanVienFullTime::hienThi() const {
    NhanVien::hienThi();
    std::cout << std::fixed << std::setprecision(0)
              << "CB: " << luongCoBan
              << ", PC: " << phuCap
              << ", Khau tru: " << tinhKhauTru()
              << ", Thuc linh: " << tinhLuong();
}
