#include "QuanLyNhanSu.h"
#include <iostream>
#include <iomanip>
#include <map>

QuanLyNhanSu::~QuanLyNhanSu() {
    for (NhanVien* nv : danhSach) {
        delete nv;
    }
    danhSach.clear();
}

bool QuanLyNhanSu::tonTaiMaNV(const std::string& maNV) const {
    for (const NhanVien* nv : danhSach) {
        if (nv->getMaNV() == maNV) return true;
    }
    return false;
}

bool QuanLyNhanSu::themNhanVien(NhanVien* nv) {
    if (nv == nullptr) return false;
    if (tonTaiMaNV(nv->getMaNV())) {
        delete nv; // Tranh ro ri bo nho neu them trung ma
        return false;
    }
    danhSach.push_back(nv);
    return true;
}

void QuanLyNhanSu::hienThiTatCa() const {
    if (danhSach.empty()) {
        std::cout << "Danh sach nhan vien dang trong!\n";
        return;
    }
    std::cout << std::left
              << std::setw(10) << "Ma NV"
              << std::setw(22) << "Ho Ten"
              << std::setw(15) << "Phong Ban"
              << std::setw(15) << "Loai NV"
              << "Thong tin & Luong\n";
    std::cout << std::string(85, '-') << "\n";

    for (const NhanVien* nv : danhSach) {
        nv->hienThi(); // Goi ham ao (da hinh)
        std::cout << "\n";
    }
}

// === TV1: Bo sung du lieu mau sau khi cac thanh vien xong class con ===
void QuanLyNhanSu::taoDuLieuMau() {
    // TODO: Include cac file .h cua TV2-TV5 va goi themNhanVien(new ...)
}

// === TV2: Sap xep danh sach ===
void QuanLyNhanSu::sapXepTheoLuongGiamDan() {
    // TODO (TV2): Cai dat sap xep giam dan theo nv->tinhLuong()
}

void QuanLyNhanSu::sapXepTheoTen() {
    // TODO (TV2): Cai dat sap xep tang dan theo nv->getHoTen()
}

// === TV3: Tim kiem & Loc ===
// 1. Tim chinh xac theo ma NV (tim thay la dung ngay vi ma NV khong trung)
void QuanLyNhanSu::timTheoMa(const std::string& maNV) const {
    for (const NhanVien* nv : danhSach) {
        if (nv->getMaNV() == maNV) {
            nv->hienThi();
            std::cout << "\n";
            return;
        }
    }
    std::cout << "Khong tim thay nhan vien!\n";
}

// 2. Tim gan dung theo ten (dung find de kiem tra ten co chua tu khoa hay khong)
void QuanLyNhanSu::timTheoTen(const std::string& tuKhoa) const {
    bool timThay = false;

    for (const NhanVien* nv : danhSach) {
        if (nv->getHoTen().find(tuKhoa) != std::string::npos) {
            nv->hienThi();
            std::cout << "\n";
            timThay = true;
        }
    }

    if (!timThay) {
        std::cout << "Khong tim thay nhan vien!\n";
    }
}

// 3. Loc theo loai nhan vien (goi ham ao getLoaiNV() - da hinh)
void QuanLyNhanSu::locTheoLoai(const std::string& loaiNV) const {
    bool timThay = false;

    for (const NhanVien* nv : danhSach) {
        if (nv->getLoaiNV() == loaiNV) {
            nv->hienThi();
            std::cout << "\n";
            timThay = true;
        }
    }

    if (!timThay) {
        std::cout << "Khong tim thay nhan vien!\n";
    }
}

// 4. Loc theo khoang luong [luongMin, luongMax]
void QuanLyNhanSu::locTheoKhoangLuong(double luongMin, double luongMax) const {
    if (luongMin < 0 || luongMax < 0 || luongMin > luongMax) {
        std::cout << "Khoang luong khong hop le!\n";
        return;
    }

    bool timThay = false;

    for (const NhanVien* nv : danhSach) {
        double luong = nv->tinhLuong(); // Goi ham ao tinhLuong() (da hinh)
        if (luong >= luongMin && luong <= luongMax) {
            nv->hienThi();
            std::cout << "\n";
            timThay = true;
        }
    }

    if (!timThay) {
        std::cout << "Khong tim thay nhan vien!\n";
    }
}

// === TV4: Thong ke & Bao cao ===
double QuanLyNhanSu::tinhTongQuyLuong() const
{
    // TODO (TV4): Cong don nv->tinhLuong()
    double tong = 0.0;
    for (const NhanVien *nv : danhSach)
    {
        if (nv != nullptr)
        {
            tong += nv->tinhLuong();
        }
    }
    return tong;
}

void QuanLyNhanSu::thongKeLuongTheoLoai() const
{
    // TODO (TV4): Thong ke tong luong theo tung loai NV (khong dung if/switch phan loai)
    if (danhSach.empty())
    {
        std::cout << "Danh sach nhan vien dang trong, khong co du lieu thong ke!\n";
        return;
    }

    std::map<std::string, double> bangThongKe;
    for (const NhanVien *nv : danhSach)
    {
        if (nv != nullptr)
        {
            bangThongKe[nv->getLoaiNV()] += nv->tinhLuong();
        }
    }

    std::cout << std::fixed << std::setprecision(0);
    std::cout << "=== THONG KE QUY LUONG THEO LOAI NHAN VIEN ===\n";
    for (const auto &[loai, tongLuong] : bangThongKe)
    {
        std::cout << "- " << std::left << std::setw(18) << loai
                  << ": " << tongLuong << " VND\n";
    }
    std::cout << "----------------------------------------------\n";
    std::cout << "- Tong cong         : " << tinhTongQuyLuong() << " VND\n";
}

void QuanLyNhanSu::hienThiLuongCaoNhatThapNhat() const
{
    // TODO (TV4): Tim NV luong cao nhat va thap nhat
    if (danhSach.empty())
    {
        std::cout << "Danh sach nhan vien dang trong!\n";
        return;
    }

    const NhanVien *nvMax = danhSach[0];
    const NhanVien *nvMin = danhSach[0];

    for (const NhanVien *nv : danhSach)
    {
        if (nv == nullptr)
            continue;
        if (nv->tinhLuong() > nvMax->tinhLuong())
        {
            nvMax = nv;
        }
        if (nv->tinhLuong() < nvMin->tinhLuong())
        {
            nvMin = nv;
        }
    }

    std::cout << std::fixed << std::setprecision(0);
    std::cout << "=== NHAN VIEN LUONG CAO NHAT ===\n";
    nvMax->hienThi();
    std::cout << "\n\n=== NHAN VIEN LUONG THAP NHAT ===\n";
    nvMin->hienThi();
    std::cout << "\n";
}

// === TV5: Doc / Ghi file ===
bool QuanLyNhanSu::luuFileCSV(const std::string& tenFile) const {
    // TODO (TV5): Luu danh sach ra file CSV
    return false;
}

bool QuanLyNhanSu::docFileCSV(const std::string& tenFile) {
    // TODO (TV5): Doc danh sach tu file CSV
    return false;
}
