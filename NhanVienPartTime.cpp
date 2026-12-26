#include "NhanVienPartTime.h"
#include <iostream>
#include <iomanip>

// Constructor:
// - Khoi tao phan thuoc tinh chung qua constructor cua lop cha NhanVien
// - Gan mac dinh soGioLam = 0, donGiaGio = 0 de tranh gia tri rac trong bo nho
// - Sau do goi setter de kiem tra hop le truoc khi gan gia tri that
NhanVienPartTime::NhanVienPartTime(const std::string& maNV,
                                   const std::string& hoTen,
                                   const std::string& phongBan,
                                   double soGioLam,
                                   double donGiaGio)
    : NhanVien(maNV, hoTen, phongBan),
      soGioLam(0),
      donGiaGio(0)
{
    setSoGioLam(soGioLam);
    setDonGiaGio(donGiaGio);
}

// Getter: Tra ve so gio lam hien tai
double NhanVienPartTime::getSoGioLam() const {
    return soGioLam;
}

// Getter: Tra ve don gia gio hien tai
double NhanVienPartTime::getDonGiaGio() const {
    return donGiaGio;
}

// Setter: Kiem tra so gio lam hop le (YC1)
// Dieu kien: >= 0 va <= 300 gio/thang. Neu sai thi tra ve false va khong cap nhat.
bool NhanVienPartTime::setSoGioLam(double gio) {
    if (gio < 0 || gio > 300)
        return false;

    soGioLam = gio;
    return true;
}

// Setter: Kiem tra don gia gio hop le (YC1)
// Dieu kien: phai lon hon 0. Neu <= 0 thi tra ve false va khong cap nhat.
bool NhanVienPartTime::setDonGiaGio(double donGia) {
    if (donGia <= 0)
        return false;

    donGiaGio = donGia;
    return true;
}

// Ham tinh luong (Da hinh): ghi de tu ham thuan ao cua lop cha
double NhanVienPartTime::tinhLuong() const {
    return soGioLam * donGiaGio;
}

// Ham tra ve loai nhan vien (dung cho chuc nang loc theo loai o QuanLyNhanSu)
std::string NhanVienPartTime::getLoaiNV() const {
    return "Part-Time";
}

// Ham hien thi thong tin nhan vien Part-Time
void NhanVienPartTime::hienThi() const {
    // Goi ham hienThi() cua lop cha truoc de in: Ma NV, Ho Ten, Phong Ban, Loai NV
    NhanVien::hienThi();

    // [DA SUA]: Dung fixed va setprecision(0) de in so tien day du, khong bi dang e+06
    std::cout << std::fixed << std::setprecision(0)
              << std::setw(12) << soGioLam
              << std::setw(15) << donGiaGio
              << std::setw(15) << tinhLuong();
}
