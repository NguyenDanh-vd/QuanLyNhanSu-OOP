// === TV2: Lop NhanVienFullTime ===
#include "NhanVienFullTime.h"
#include <iostream>
#include <iomanip>
#include <stdexcept> // De dung std::invalid_argument
#include <sstream>
#include <stdexcept>


// Constructor:
// Kiem tra du lieu ngay khi tao doi tuong; neu sai thi nem ngoai le bao loi ngay
NhanVienFullTime::NhanVienFullTime(const std::string& maNV,
                                   const std::string& hoTen,
                                   const std::string& phongBan,
                                   double luongCoBan,
                                   double phuCap,
                                   int soNgayNghi)
    : NhanVien(maNV, hoTen, phongBan),
      luongCoBan(0),
      phuCap(0),
      soNgayNghi(0)
{
    if (!setLuongCoBan(luongCoBan)) {
        throw std::invalid_argument("Luong co ban khong hop le (phai > 0)!");
    }
    if (!setPhuCap(phuCap)) {
        throw std::invalid_argument("Phu cap khong hop le (phai >= 0)!");
    }
    if (!setSoNgayNghi(soNgayNghi)) {
        throw std::invalid_argument("So ngay nghi khong hop le (phai tu 0 den 26)!");
    }
}

double NhanVienFullTime::getLuongCoBan() const {
    return luongCoBan;
}

double NhanVienFullTime::getPhuCap() const {
    return phuCap;
}

int NhanVienFullTime::getSoNgayNghi() const {
    return soNgayNghi;
}

bool NhanVienFullTime::setLuongCoBan(double luong) {
    if (luong <= 0)
        return false;

    luongCoBan = luong;
    return true;
}

bool NhanVienFullTime::setPhuCap(double tien) {
    if (tien < 0)
        return false;

    phuCap = tien;
    return true;
}

bool NhanVienFullTime::setSoNgayNghi(int soNgay) {
    if (soNgay < 0 || soNgay > NGAY_CONG_CHUAN)
        return false;

    soNgayNghi = soNgay;
    return true;
}

// Luong = luong co ban x (so ngay di lam / 26) + phu cap
double NhanVienFullTime::tinhLuong() const {
    return luongCoBan * ((NGAY_CONG_CHUAN - soNgayNghi) / (double)NGAY_CONG_CHUAN) + phuCap;
}

std::string NhanVienFullTime::getLoaiNV() const {
    return "Full-Time";
}

void NhanVienFullTime::hienThi() const {
    NhanVien::hienThi();

    std::cout << std::fixed << std::setprecision(0)
              << "LCB: " << luongCoBan
              << " | PC: " << phuCap
              << " | Nghi: " << soNgayNghi << " ngay"
              << " | Luong: " << tinhLuong() << " VND";
}

std::string NhanVienFullTime::toCSV() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(0)
        << getLoaiNV() << ","
        << maNV << ","
        << hoTen << ","
        << phongBan << ","
        << luongCoBan << ","
        << phuCap << ","
        << soNgayNghi << ","
        << tinhLuong();
    return oss.str();
}
