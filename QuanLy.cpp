// === TV5: Lop QuanLy ===
#include "QuanLy.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

QuanLy::QuanLy(const std::string& maNV,
               const std::string& hoTen,
               const std::string& phongBan,
               double luongCoBan,
               double phuCapChucVu,
               double thuongKPI)
    : NhanVien(maNV, hoTen, phongBan) {
    setLuongCoBan(luongCoBan);
    setPhuCapChucVu(phuCapChucVu);
    setThuongKPI(thuongKPI);
}

double QuanLy::getLuongCoBan() const {
    return luongCoBan;
}

double QuanLy::getPhuCapChucVu() const {
    return phuCapChucVu;
}

double QuanLy::getThuongKPI() const {
    return thuongKPI;
}

void QuanLy::setLuongCoBan(double val) {
    if (val <= 0) {
        throw std::invalid_argument("Luong co ban phai lon hon 0!");
    }
    luongCoBan = val;
}

void QuanLy::setPhuCapChucVu(double val) {
    if (val < 0) {
        throw std::invalid_argument("Phu cap chuc vu khong duoc am!");
    }
    phuCapChucVu = val;
}

void QuanLy::setThuongKPI(double val) {
    if (val < 0) {
        throw std::invalid_argument("Thuong KPI khong duoc am!");
    }
    thuongKPI = val;
}

double QuanLy::tinhLuong() const {
    return luongCoBan + phuCapChucVu + thuongKPI;
}

std::string QuanLy::getLoaiNV() const {
    return "QuanLy";
}

void QuanLy::hienThi() const {
    NhanVien::hienThi();
    std::cout << std::fixed << std::setprecision(0);
    std::cout << "LCB: " << luongCoBan
              << " | PC: " << phuCapChucVu
              << " | KPI: " << thuongKPI
              << " | Tong: " << tinhLuong() << " VND";
}

std::string QuanLy::toCSV() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(0)
        << getLoaiNV() << ","
        << maNV << ","
        << hoTen << ","
        << phongBan << ","
        << luongCoBan << ","
        << phuCapChucVu << ","
        << thuongKPI << ","
        << tinhLuong();
    return oss.str();
}
