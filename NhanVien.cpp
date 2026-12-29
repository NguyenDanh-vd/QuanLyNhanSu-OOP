// === TV1: Lop cha truu tuong NhanVien ===
#include "NhanVien.h"
#include <cctype>
#include <iomanip>
#include <stdexcept>

static bool laChuoiRong(const std::string& s) {
    for (unsigned char c : s) {
        if (!std::isspace(c)) return false;
    }
    return true;
}

NhanVien::NhanVien(const std::string& maNV, const std::string& hoTen, const std::string& phongBan) {
    if (laChuoiRong(maNV)) {
        throw std::invalid_argument("Ma nhan vien khong duoc de trong!");
    }
    if (laChuoiRong(hoTen)) {
        throw std::invalid_argument("Ho ten khong duoc de trong!");
    }
    if (laChuoiRong(phongBan)) {
        throw std::invalid_argument("Phong ban khong duoc de trong!");
    }
    this->maNV = maNV;
    this->hoTen = hoTen;
    this->phongBan = phongBan;
}

std::string NhanVien::getMaNV() const { return maNV; }
std::string NhanVien::getHoTen() const { return hoTen; }
std::string NhanVien::getPhongBan() const { return phongBan; }

bool NhanVien::setHoTen(const std::string& tenMoi) {
    if (laChuoiRong(tenMoi)) return false;
    hoTen = tenMoi;
    return true;
}

bool NhanVien::setPhongBan(const std::string& pbMoi) {
    if (laChuoiRong(pbMoi)) return false;
    phongBan = pbMoi;
    return true;
}

void NhanVien::hienThi() const {
    std::cout << std::left
              << std::setw(10) << maNV
              << std::setw(22) << hoTen
              << std::setw(15) << phongBan
              << std::setw(15) << getLoaiNV();
}
