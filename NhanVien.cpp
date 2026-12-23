#include "NhanVien.h"
#include <iomanip>

NhanVien::NhanVien(const std::string& maNV, const std::string& hoTen, const std::string& phongBan) {
    this->maNV = maNV.empty() ? "UNKNOWN" : maNV;
    this->hoTen = hoTen.empty() ? "Chua co ten" : hoTen;
    this->phongBan = phongBan.empty() ? "Chua phan bo" : phongBan;
}

std::string NhanVien::getMaNV() const { return maNV; }
std::string NhanVien::getHoTen() const { return hoTen; }
std::string NhanVien::getPhongBan() const { return phongBan; }

bool NhanVien::setHoTen(const std::string& tenMoi) {
    if (tenMoi.empty()) return false;
    hoTen = tenMoi;
    return true;
}

bool NhanVien::setPhongBan(const std::string& pbMoi) {
    if (pbMoi.empty()) return false;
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
