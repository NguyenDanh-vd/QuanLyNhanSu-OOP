#include "NhanVienFullTime.h"
#include <iomanip>
#include <stdexcept>

NhanVienFullTime::NhanVienFullTime(const std::string& ma, const std::string& ten,
                                   const std::string& pb, double luongCoBan,
                                   double phuCap, int soNgayNghi)
    : NhanVien(ma, ten, pb), luongCoBan(0), phuCap(0), soNgayNghi(0) {
    if (!setLuongVaPhuCap(luongCoBan, phuCap))
        throw std::invalid_argument("Luong co ban phai > 0, phu cap phai >= 0");
    if (!setSoNgayNghi(soNgayNghi))
        throw std::invalid_argument("So ngay nghi phai tu 0 den 26");
}

double NhanVienFullTime::getLuongCoBan() const { return luongCoBan; }
double NhanVienFullTime::getPhuCap() const { return phuCap; }
int NhanVienFullTime::getSoNgayNghi() const { return soNgayNghi; }

bool NhanVienFullTime::setLuongVaPhuCap(double luongMoi, double phuCapMoi) {
    if (luongMoi <= 0 || phuCapMoi < 0) return false;
    luongCoBan = luongMoi;
    phuCap = phuCapMoi;
    return true;
}

bool NhanVienFullTime::setSoNgayNghi(int soNgay) {
    if (soNgay < 0 || soNgay > NGAY_CONG_CHUAN) return false;
    soNgayNghi = soNgay;
    return true;
}

double NhanVienFullTime::tinhLuong() const {
    return luongCoBan * ((NGAY_CONG_CHUAN - soNgayNghi) / (double)NGAY_CONG_CHUAN) + phuCap;
}

std::string NhanVienFullTime::getLoaiNV() const { return "Full-Time"; }

void NhanVienFullTime::hienThi() const {
    NhanVien::hienThi();
    std::cout << std::fixed << std::setprecision(0)
              << "LCB: " << luongCoBan
              << " | PC: " << phuCap
              << " | Nghi: " << soNgayNghi << " ngay"
              << " | Luong: " << tinhLuong() << " VND";
}
