#include "NhanVienFullTime.h"
#include <ctime>
#include <iomanip>
#include <stdexcept>

// Gia tri mac dinh cua quy dinh chung
int NhanVienFullTime::ngayCongChuan = 26;
int NhanVienFullTime::nghiToiDa = 2;
double NhanVienFullTime::tienChuyenCan = 520000;
double NhanVienFullTime::tienComMotNgay = 25000;
double NhanVienFullTime::tienTangCaMotGio = 45000;

NhanVienFullTime::NhanVienFullTime(const std::string& ma, const std::string& ten,
                                   const std::string& pb, double luongCoBan,
                                   double phuCap, int soNgayNghi)
    : NhanVien(ma, ten, pb), luongCoBan(0), phuCap(0), soNgayNghi(0), gioTangCa(0) {
    if (!capNhatLuong(luongCoBan, phuCap))
        throw std::invalid_argument("Luong co ban phai > 0, phu cap phai >= 0");
    if (!capNhatChamCong(soNgayNghi, 0))
        throw std::invalid_argument("So ngay nghi phai tu 0 den " + std::to_string(ngayCongChuan));
}

bool NhanVienFullTime::capNhatLuong(double luongMoi, double phuCapMoi) {
    if (luongMoi <= 0 || phuCapMoi < 0) return false;
    luongCoBan = luongMoi;
    phuCap = phuCapMoi;
    return true;
}

bool NhanVienFullTime::capNhatChamCong(int soNgay, double soGio) {
    if (soNgay < 0 || soNgay > ngayCongChuan || soGio < 0) return false;
    soNgayNghi = soNgay;
    gioTangCa = soGio;
    return true;
}

int NhanVienFullTime::demNgayCong(int thang, int nam) {
    int dem = 0;
    for (int ngay = 1; ngay <= 31; ngay++) {
        std::tm lich = {};
        lich.tm_mday = ngay;
        lich.tm_mon = thang - 1;
        lich.tm_year = nam - 1900;
        lich.tm_hour = 12;
        std::mktime(&lich);
        if (lich.tm_mon != thang - 1) break;
        if (lich.tm_wday != 0) dem++;
    }
    return dem;
}

bool NhanVienFullTime::setThangTinhLuong(int thang, int nam) {
    if (thang < 1 || thang > 12 || nam < 2000 || nam > 2100) return false;
    ngayCongChuan = demNgayCong(thang, nam);
    return true;
}

bool NhanVienFullTime::setChuyenCan(int soNgayToiDa, double soTien) {
    if (soNgayToiDa < 0 || soTien < 0) return false;
    nghiToiDa = soNgayToiDa;
    tienChuyenCan = soTien;
    return true;
}

bool NhanVienFullTime::setDonGia(double tienCom, double tienTangCa) {
    if (tienCom < 0 || tienTangCa < 0) return false;
    tienComMotNgay = tienCom;
    tienTangCaMotGio = tienTangCa;
    return true;
}

int NhanVienFullTime::getNgayCongChuan() { return ngayCongChuan; }
double NhanVienFullTime::getLuongCoBan() const { return luongCoBan; }
double NhanVienFullTime::getPhuCap() const { return phuCap; }
int NhanVienFullTime::getSoNgayNghi() const { return soNgayNghi; }
double NhanVienFullTime::getGioTangCa() const { return gioTangCa; }

int NhanVienFullTime::tinhSoNgayLam() const {
    if (soNgayNghi >= ngayCongChuan) return 0;
    return ngayCongChuan - soNgayNghi;
}

double NhanVienFullTime::tinhLuongTheoCong() const {
    return luongCoBan * tinhSoNgayLam() / ngayCongChuan;
}

double NhanVienFullTime::tinhTienTangCa() const { return gioTangCa * tienTangCaMotGio; }

double NhanVienFullTime::tinhTienCom() const { return tinhSoNgayLam() * tienComMotNgay; }

double NhanVienFullTime::tinhChuyenCan() const {
    if (soNgayNghi > nghiToiDa) return 0;
    return tienChuyenCan;
}

double NhanVienFullTime::tinhLuong() const {
    return tinhLuongTheoCong() + tinhTienTangCa() + tinhTienCom() + tinhChuyenCan() + phuCap;
}

std::string NhanVienFullTime::getLoaiNV() const { return "Full-Time"; }

void NhanVienFullTime::hienThi() const {
    NhanVien::hienThi();
    std::cout << std::fixed << std::setprecision(0)
              << "Cong: " << tinhSoNgayLam() << "/" << ngayCongChuan
              << ", Luong cong: " << tinhLuongTheoCong()
              << ", Tang ca: " << tinhTienTangCa()
              << ", Com: " << tinhTienCom()
              << ", Chuyen can: " << tinhChuyenCan()
              << ", PC: " << phuCap
              << ", Thuc linh: " << tinhLuong();
}
