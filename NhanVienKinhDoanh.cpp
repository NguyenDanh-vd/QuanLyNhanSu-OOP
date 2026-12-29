// === TV4: Lop NhanVienKinhDoanh ===
#include "NhanVienKinhDoanh.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

NhanVienKinhDoanh::NhanVienKinhDoanh(const std::string &maNV,
                                     const std::string &hoTen,
                                     const std::string &phongBan,
                                     double luongCoBan,
                                     double doanhSo,
                                     double phanTramHoaHong)
    : NhanVien(maNV, hoTen, phongBan),
      luongCoBan(0.0),
      doanhSo(0.0),
      phanTramHoaHong(0.0)
{
    if (!setLuongCoBan(luongCoBan))
    {
        throw std::invalid_argument("Loi: Luong co ban phai lon hon 0.");
    }
    if (!setDoanhSo(doanhSo))
    {
        throw std::invalid_argument("Loi: Doanh so phai lon hon hoac bang 0.");
    }
    if (!setPhanTramHoaHong(phanTramHoaHong))
    {
        throw std::invalid_argument("Loi: Phan tram hoa hong phai trong khoang [0, 100].");
    }
}

double NhanVienKinhDoanh::getLuongCoBan() const
{
    return luongCoBan;
}

double NhanVienKinhDoanh::getDoanhSo() const
{
    return doanhSo;
}

double NhanVienKinhDoanh::getPhanTramHoaHong() const
{
    return phanTramHoaHong;
}

bool NhanVienKinhDoanh::setLuongCoBan(double luongMoi)
{
    if (luongMoi <= 0)
        return false;
    luongCoBan = luongMoi;
    return true;
}

bool NhanVienKinhDoanh::setDoanhSo(double doanhSoMoi)
{
    if (doanhSoMoi < 0)
        return false;
    doanhSo = doanhSoMoi;
    return true;
}

bool NhanVienKinhDoanh::setPhanTramHoaHong(double phanTramMoi)
{
    if (phanTramMoi < 0.0 || phanTramMoi > 100.0)
        return false;
    phanTramHoaHong = phanTramMoi;
    return true;
}

double NhanVienKinhDoanh::tinhLuong() const
{
    return luongCoBan + doanhSo * (phanTramHoaHong / 100.0);
}

std::string NhanVienKinhDoanh::getLoaiNV() const
{
    return "Kinh Doanh";
}

void NhanVienKinhDoanh::hienThi() const
{
    NhanVien::hienThi();
    std::cout << std::fixed << std::setprecision(0)
              << "LCB: " << luongCoBan
              << " | DS: " << doanhSo
              << " | HH: " << std::defaultfloat << std::setprecision(6) << phanTramHoaHong << "%"
              << std::fixed << std::setprecision(0)
              << " | Luong: " << tinhLuong() << " VND";
}

std::string NhanVienKinhDoanh::toCSV() const
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(0)
        << getLoaiNV() << ","
        << maNV << ","
        << hoTen << ","
        << phongBan << ","
        << luongCoBan << ","
        << doanhSo << ","
        << std::defaultfloat << std::setprecision(6) << phanTramHoaHong << ","
        << std::fixed << std::setprecision(0) << tinhLuong();
    return oss.str();
}
