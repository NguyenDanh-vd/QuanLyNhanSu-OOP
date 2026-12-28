#include "QuanLyNhanSu.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <fstream>
#include <algorithm>
#include <sstream>
#include "NhanVienFullTime.h"
#include "NhanVienPartTime.h"
#include "NhanVienKinhDoanh.h"
#include "QuanLy.h"
#include "NhanVienFullTime.h"
#include "NhanVienPartTime.h"
#include "NhanVienKinhDoanh.h"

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

// === TV1: Du lieu mau (8 nhan vien, moi loai 2 nguoi) ===
void QuanLyNhanSu::taoDuLieuMau() {
    themNhanVien(new NhanVienFullTime("FT01", "Nguyen Van An", "Ky Thuat", 15000000, 1500000, 0));
    themNhanVien(new NhanVienFullTime("FT02", "Tran Thi Binh", "Hanh Chinh", 13000000, 1000000, 2));

    themNhanVien(new NhanVienPartTime("PT01", "Le Hoang Cuong", "Ho Tro", 80, 50000));
    themNhanVien(new NhanVienPartTime("PT02", "Pham Minh Dung", "Marketing", 60, 65000));

    themNhanVien(new NhanVienKinhDoanh("KD01", "Vo Thanh Em", "Kinh Doanh", 10000000, 120000000, 5));
    themNhanVien(new NhanVienKinhDoanh("KD02", "Dang Thi Phuong", "Kinh Doanh", 11000000, 80000000, 4.5));

    themNhanVien(new QuanLy("QL01", "Hoang Gia Huy", "Ban Giam Doc", 25000000, 5000000, 4000000));
    themNhanVien(new QuanLy("QL02", "Bui Ngoc Khanh", "Ky Thuat", 22000000, 4000000, 3000000));
}

 main
// === TV2: Sap xep danh sach ===
static std::string layTen(const std::string& hoTen) {
    std::size_t viTri = hoTen.rfind(' ');
    if (viTri == std::string::npos) return hoTen;
    return hoTen.substr(viTri + 1);
}

void QuanLyNhanSu::sapXepTheoLuongGiamDan() {
    std::stable_sort(danhSach.begin(), danhSach.end(),
        [](const NhanVien* a, const NhanVien* b) {
            return a->tinhLuong() > b->tinhLuong(); // Goi ham ao (da hinh)
        });
}

void QuanLyNhanSu::sapXepTheoTen() {
    std::stable_sort(danhSach.begin(), danhSach.end(),
        [](const NhanVien* a, const NhanVien* b) {
            std::string tenA = layTen(a->getHoTen());
            std::string tenB = layTen(b->getHoTen());
            if (tenA != tenB) return tenA < tenB;
            return a->getHoTen() < b->getHoTen(); // Trung ten thi so ca ho ten
        });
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
    std::ofstream out(tenFile);
    if (!out.is_open()) {
        return false;
    }

    // Ghi dong tieu de CSV chung cho ca 4 loai nhan vien
    out << "LoaiNV,MaNV,HoTen,PhongBan,ThuocTinh1,ThuocTinh2,ThuocTinh3,TongLuong\n";
    out << std::fixed << std::setprecision(0);

    for (const NhanVien* nv : danhSach) {
        if (nv == nullptr) continue;

        if (const QuanLy* ql = dynamic_cast<const QuanLy*>(nv)) {
            out << ql->getLoaiNV() << ","
                << ql->getMaNV() << ","
                << ql->getHoTen() << ","
                << ql->getPhongBan() << ","
                << ql->getLuongCoBan() << ","
                << ql->getPhuCapChucVu() << ","
                << ql->getThuongKPI() << ","
                << ql->tinhLuong() << "\n";
        }
        else if (const NhanVienFullTime* ft = dynamic_cast<const NhanVienFullTime*>(nv)) {
            out << ft->getLoaiNV() << ","
                << ft->getMaNV() << ","
                << ft->getHoTen() << ","
                << ft->getPhongBan() << ","
                << ft->getLuongCoBan() << ","
                << ft->getPhuCap() << ","
                << ft->getSoNgayNghi() << ","
                << ft->tinhLuong() << "\n";
        }
        else if (const NhanVienPartTime* pt = dynamic_cast<const NhanVienPartTime*>(nv)) {
            out << pt->getLoaiNV() << ","
                << pt->getMaNV() << ","
                << pt->getHoTen() << ","
                << pt->getPhongBan() << ","
                << pt->getSoGioLam() << ","
                << pt->getDonGiaGio() << ",,"
                << pt->tinhLuong() << "\n";
        }
        else if (const NhanVienKinhDoanh* kd = dynamic_cast<const NhanVienKinhDoanh*>(nv)) {
            out << kd->getLoaiNV() << ","
                << kd->getMaNV() << ","
                << kd->getHoTen() << ","
                << kd->getPhongBan() << ","
                << kd->getLuongCoBan() << ","
                << kd->getDoanhSo() << ","
                << kd->getPhanTramHoaHong() << ","
                << kd->tinhLuong() << "\n";
        }
        else {
            out << nv->getLoaiNV() << ","
                << nv->getMaNV() << ","
                << nv->getHoTen() << ","
                << nv->getPhongBan() << ",,,,"
                << nv->tinhLuong() << "\n";
        }
    }

    out.close();
    return true;
}

bool QuanLyNhanSu::docFileCSV(const std::string& tenFile) {
    std::ifstream in(tenFile);
    if (!in.is_open()) {
        return false;
    }

    std::string line;
    // Bo qua dong tieu de
    if (!std::getline(in, line)) {
        return false;
    }

    int soLuongThem = 0;
    while (std::getline(in, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string loai, ma, ten, phongBan, s1, s2, s3, sTong;

        std::getline(ss, loai, ',');
        std::getline(ss, ma, ',');
        std::getline(ss, ten, ',');
        std::getline(ss, phongBan, ',');
        std::getline(ss, s1, ',');
        std::getline(ss, s2, ',');
        std::getline(ss, s3, ',');
        std::getline(ss, sTong, ',');

        if (ma.empty()) continue;

        try {
            double v1 = s1.empty() ? 0.0 : std::stod(s1);
            double v2 = s2.empty() ? 0.0 : std::stod(s2);
            double v3 = s3.empty() ? 0.0 : std::stod(s3);

            NhanVien* nvMoi = nullptr;

            if (loai == "QuanLy" || loai == "Quan Ly") {
                nvMoi = new QuanLy(ma, ten, phongBan, v1, v2, v3);
            }
            else if (loai == "Full-Time" || loai == "FullTime") {
                nvMoi = new NhanVienFullTime(ma, ten, phongBan, v1, v2, static_cast<int>(v3));
            }
            else if (loai == "Part-Time" || loai == "PartTime") {
                nvMoi = new NhanVienPartTime(ma, ten, phongBan, v1, v2);
            }
            else if (loai == "KinhDoanh" || loai == "Kinh Doanh") {
                nvMoi = new NhanVienKinhDoanh(ma, ten, phongBan, v1, v2, v3);
            }

            if (nvMoi != nullptr && themNhanVien(nvMoi)) {
                soLuongThem++;
            }
        }
        catch (...) {
            // Bo qua dong bi sai dinh dang so hoac du lieu khong hop le
            continue;
        }
    }

    in.close();
    std::cout << "=> Da doc va nap " << soLuongThem << " nhan vien tu file CSV.\n";
    return true;
}
