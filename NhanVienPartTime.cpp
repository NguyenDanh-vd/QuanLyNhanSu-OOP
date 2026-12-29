// === TV3: Lop NhanVienPartTime ===
#include "NhanVienPartTime.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <stdexcept> // Them thu vien nay de dung std::invalid_argument

// Constructor:
// Kiem tra du lieu ngay khi tao doi tuong; neu sai thi nem ngoai le bao loi ngay
NhanVienPartTime::NhanVienPartTime(const std::string& maNV,
                                   const std::string& hoTen,
                                   const std::string& phongBan,
                                   double soGioLam,
                                   double donGiaGio)
    : NhanVien(maNV, hoTen, phongBan),
      soGioLam(0),
      donGiaGio(0)
{
    if (!setSoGioLam(soGioLam)) {
        throw std::invalid_argument("So gio lam khong hop le (phai >= 0)!");
    }
    if (!setDonGiaGio(donGiaGio)) {
        throw std::invalid_argument("Don gia gio khong hop le (phai > 0)!");
    }
}

double NhanVienPartTime::getSoGioLam() const {
    return soGioLam;
}

double NhanVienPartTime::getDonGiaGio() const {
    return donGiaGio;
}

// [DA SUA]: Bo gioi han <= 300, chi kiem tra gio >= 0 cho khop file D2
bool NhanVienPartTime::setSoGioLam(double gio) {
    if (gio < 0)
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

    std::cout << "Gio: " << std::defaultfloat << std::setprecision(6) << soGioLam
              << std::fixed << std::setprecision(0)
              << " | DonGia: " << donGiaGio
              << " | Luong: " << tinhLuong() << " VND";
}

std::string NhanVienPartTime::toCSV() const {
    std::ostringstream oss;
    oss << getLoaiNV() << ","
        << maNV << ","
        << hoTen << ","
        << phongBan << ","
        << std::defaultfloat << std::setprecision(6) << soGioLam << ","
        << std::fixed << std::setprecision(0) << donGiaGio << ",,"
        << tinhLuong();
    return oss.str();
}
