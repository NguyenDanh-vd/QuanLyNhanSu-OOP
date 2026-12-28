#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include "NhanVienFullTime.h"
#include "NhanVienKinhDoanh.h"
#include "NhanVienPartTime.h"
#include "QuanLy.h"
#include "QuanLyNhanSu.h"

// main.cpp chi lo menu va nhap lieu.
// Tinh luong, kiem tra trung ma, sap xep, thong ke deu nam trong cac class.

// ===== Ham ho tro nhap lieu =====
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

double nhapSoKhongAm(const std::string& thongBao) {
    double val;
    while (true) {
        std::cout << thongBao;
        if (std::cin >> val && val >= 0) {
            clearInput();
            return val;
        }
        if (std::cin.eof()) throw std::runtime_error("Het du lieu nhap");
        std::cout << "  [!] Vui long nhap so >= 0!\n";
        clearInput();
    }
}

int nhapSoNguyen(const std::string& thongBao) {
    int val;
    while (true) {
        std::cout << thongBao;
        if (std::cin >> val) {
            clearInput();
            return val;
        }
        if (std::cin.eof()) throw std::runtime_error("Het du lieu nhap");
        std::cout << "  [!] Vui long nhap so nguyen!\n";
        clearInput();
    }
}

std::string nhapChuoi(const std::string& thongBao) {
    std::string s;
    while (true) {
        std::cout << thongBao;
        if (!std::getline(std::cin, s)) throw std::runtime_error("Het du lieu nhap");
        if (s.find_first_not_of(" \t\r") != std::string::npos) return s;
        std::cout << "  [!] Khong duoc de trong!\n";
    }
}

// ===== 2. Them nhan vien =====
// Tao dung loai nhan vien nguoi dung chon. Du lieu sai thi nem loi.
NhanVien* taoNhanVien(int loai, const std::string& ma, const std::string& ten, const std::string& phongBan) {
    if (loai == 1) {
        double luongCB = nhapSoKhongAm("Nhap luong co ban: ");
        double phuCap = nhapSoKhongAm("Nhap phu cap: ");
        int ngayNghi = nhapSoNguyen("Nhap so ngay nghi (0-26): ");
        return new NhanVienFullTime(ma, ten, phongBan, luongCB, phuCap, ngayNghi);
    }
    if (loai == 2) {
        double gio = nhapSoKhongAm("Nhap so gio lam (0-300): ");
        double donGia = nhapSoKhongAm("Nhap don gia gio: ");
        NhanVienPartTime* pt = new NhanVienPartTime(ma, ten, phongBan, gio, donGia);
        if (!pt->setSoGioLam(gio) || !pt->setDonGiaGio(donGia)) {
            delete pt;
            throw std::invalid_argument("So gio phai tu 0 den 300, don gia phai > 0");
        }
        return pt;
    }
    if (loai == 3) {
        double luongCB = nhapSoKhongAm("Nhap luong co ban: ");
        double doanhSo = nhapSoKhongAm("Nhap doanh so: ");
        double hoaHong = nhapSoKhongAm("Nhap % hoa hong (0-100): ");
        return new NhanVienKinhDoanh(ma, ten, phongBan, luongCB, doanhSo, hoaHong);
    }
    double luongCB = nhapSoKhongAm("Nhap luong co ban: ");
    double phuCap = nhapSoKhongAm("Nhap phu cap chuc vu: ");
    double thuong = nhapSoKhongAm("Nhap thuong KPI: ");
    return new QuanLy(ma, ten, phongBan, luongCB, phuCap, thuong);
}

void menuThemNhanVien(QuanLyNhanSu& qlns) {
    std::cout << "\n--- THEM NHAN VIEN ---\n";
    std::cout << "1. Full-Time\n2. Part-Time\n3. Kinh Doanh\n4. Quan Ly\n0. Quay lai\n";
    int loai = nhapSoNguyen("Chon loai: ");
    if (loai == 0) return;
    if (loai < 0 || loai > 4) {
        std::cout << "[!] Lua chon khong hop le!\n";
        return;
    }

    std::string ma = nhapChuoi("Nhap ma NV: ");
    std::string ten = nhapChuoi("Nhap ho ten: ");
    std::string phongBan = nhapChuoi("Nhap phong ban: ");

    try {
        NhanVien* nv = taoNhanVien(loai, ma, ten, phongBan);
        // Trung ma thi themNhanVien() da tu delete nv, khong delete lan nua
        if (qlns.themNhanVien(nv))
            std::cout << "=> Them nhan vien thanh cong!\n";
        else
            std::cout << "=> [!] Ma nhan vien da ton tai, khong the them!\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "=> [!] " << e.what() << "\n";
    }
}

// ===== 3. Sap xep =====
void menuSapXep(QuanLyNhanSu& qlns) {
    std::cout << "\n--- SAP XEP DANH SACH ---\n";
    std::cout << "1. Theo luong giam dan\n2. Theo ten A-Z\n0. Quay lai\n";
    switch (nhapSoNguyen("Chon: ")) {
        case 1: qlns.sapXepTheoLuongGiamDan(); break;
        case 2: qlns.sapXepTheoTen(); break;
        case 0: return;
        default: std::cout << "[!] Lua chon khong hop le!\n"; return;
    }
    qlns.hienThiTatCa();
}

// ===== 4. Tim kiem & Loc =====
void menuTimKiem(const QuanLyNhanSu& qlns) {
    std::cout << "\n--- TIM KIEM & LOC ---\n";
    std::cout << "1. Tim theo ma NV\n2. Tim theo ten\n3. Loc theo loai\n4. Loc theo khoang luong\n0. Quay lai\n";
    switch (nhapSoNguyen("Chon: ")) {
        case 1: qlns.timTheoMa(nhapChuoi("Nhap ma NV: ")); break;
        case 2: qlns.timTheoTen(nhapChuoi("Nhap ten can tim: ")); break;
        case 3: {
            const std::string cacLoai[] = {"Full-Time", "Part-Time", "Kinh Doanh", "QuanLy"};
            int loai = nhapSoNguyen("1. Full-Time  2. Part-Time  3. Kinh Doanh  4. Quan Ly\nChon loai: ");
            if (loai >= 1 && loai <= 4) qlns.locTheoLoai(cacLoai[loai - 1]);
            else std::cout << "[!] Lua chon khong hop le!\n";
            break;
        }
        case 4: {
            double min = nhapSoKhongAm("Luong tu: ");
            double max = nhapSoKhongAm("Den: ");
            qlns.locTheoKhoangLuong(min, max);
            break;
        }
        case 0: break;
        default: std::cout << "[!] Lua chon khong hop le!\n"; break;
    }
}

// ===== 5. Thong ke =====
void menuThongKe(const QuanLyNhanSu& qlns) {
    std::cout << "\n";
    qlns.thongKeLuongTheoLoai();
    std::cout << "\n";
    qlns.hienThiLuongCaoNhatThapNhat();
}

// ===== 6. Luu / Doc file CSV =====
void menuFileCSV(QuanLyNhanSu& qlns) {
    std::cout << "\n--- LUU / DOC FILE CSV ---\n";
    std::cout << "1. Luu danh sach ra file CSV\n2. Doc danh sach tu file CSV\n0. Quay lai\n";
    int chon = nhapSoNguyen("Chon: ");
    if (chon == 0) return;
    if (chon != 1 && chon != 2) {
        std::cout << "[!] Lua chon khong hop le!\n";
        return;
    }

    std::string tenFile = nhapChuoi("Nhap ten file (vd: nhansu.csv): ");
    if (chon == 1)
        std::cout << (qlns.luuFileCSV(tenFile) ? "=> Luu file thanh cong!\n" : "=> [!] Khong the luu file!\n");
    else
        std::cout << (qlns.docFileCSV(tenFile) ? "=> Doc file thanh cong!\n" : "=> [!] Khong the doc file!\n");
}

int main() {
    QuanLyNhanSu qlns;
    qlns.taoDuLieuMau();

    try {
        int choice;
        do {
            std::cout << "\n=== QUAN LY NHAN SU & TINH LUONG ===\n";
            std::cout << "1. Hien thi tat ca nhan vien\n";
            std::cout << "2. Them nhan vien moi\n";
            std::cout << "3. Sap xep danh sach\n";
            std::cout << "4. Tim kiem & Loc\n";
            std::cout << "5. Thong ke & Bao cao luong\n";
            std::cout << "6. Luu / Doc file CSV\n";
            std::cout << "0. Thoat\n";
            choice = nhapSoNguyen("Chon chuc nang: ");

            switch (choice) {
                case 1: qlns.hienThiTatCa(); break;
                case 2: menuThemNhanVien(qlns); break;
                case 3: menuSapXep(qlns); break;
                case 4: menuTimKiem(qlns); break;
                case 5: menuThongKe(qlns); break;
                case 6: menuFileCSV(qlns); break;
                case 0: std::cout << "Tam biet!\n"; break;
                default: std::cout << "[!] Khong co chuc nang nay!\n"; break;
            }
        } while (choice != 0);
    } catch (const std::runtime_error& e) {
        std::cout << "\n" << e.what() << "\n";
    }
    return 0;
}
