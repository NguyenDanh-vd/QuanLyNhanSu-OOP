#include "NhanVienPartTime.h"
#include "NhanVienPartTime.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

NhanVienPartTime::NhanVienPartTime(const std::string& maNV,
                                   const std::string& hoTen,
                                   const std::string& phongBan,
                                   double soGioLam,
                                   double donGiaGio)
    : NhanVien(maNV, hoTen, phongBan),
      soGioLam(0),
      donGiaGio(0)
{
    // Constructor phai tu choi du lieu khong hop le.
    if (!setSoGioLam(soGioLam) || !setDonGiaGio(donGiaGio)) {
        throw std::invalid_argument("So gio lam hoac don gia gio khong hop le!");
    }
}

double NhanVienPartTime::getSoGioLam() const {
    return soGioLam;
}

double NhanVienPartTime::getDonGiaGio() const {
    return donGiaGio;
}

bool NhanVienPartTime::setSoGioLam(double gio) {
    if (gio < 0 || gio > 300)
        return false;

    soGioLam = gio;
    return true;
}

bool NhanVienPartTime::setDonGiaGio(double donGia) {
    if (donGia <= 0)
        return false;

    donGiaGio = donGia;
    return true;
}

double NhanVienPartTime::tinhLuong() const {
    return soGioLam * donGiaGio;
}

std::string NhanVienPartTime::getLoaiNV() const {
    return "Part-Time";
}

void NhanVienPartTime::hienThi() const {
    NhanVien::hienThi();

    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrec = std::cout.precision();

    std::cout << std::setw(12) << soGioLam
              << std::fixed << std::setprecision(0)
              << std::setw(15) << donGiaGio
              << std::setw(15) << tinhLuong();

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrec);
}

// TODO (TV3): Cai dat cac phuong thuc cua NhanVienPartTime
