#include "QuanLy.h"
#include <iostream>
#include <iomanip>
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
    if (val < 0) {
        throw std::invalid_argument("Luong co ban khong duoc am!");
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
    if (val <= 0) {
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
    std::cout << std::fixed << std::setprecision(0);
    std::cout << std::left
        << std::setw(10) << getMaNV()
        << std::setw(22) << getHoTen()
        << std::setw(15) << getPhongBan()
        << std::setw(15) << getLoaiNV()
        << "LCB: " << luongCoBan
        << " | PC: " << phuCapChucVu
        << " | KPI: " << thuongKPI
        << " | Tong: " << tinhLuong() << " VND";
}
