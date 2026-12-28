#include <iostream>
#include "QuanLyNhanSu.h"
#include <limits>
#include <string>
#include <stdexcept>
#include "QuanLy.h"

// TODO (TV5): Xay dung menu Console goi cac ham cua QuanLyNhanSu.
// Khong viet logic tinh toan/kiem tra trung ma truc tiep trong main().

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
        std::cout << "  [!] Vui long nhap so >= 0!\n";
        clearInput();
    }
}

void menuThemQuanLy(QuanLyNhanSu& qlns) {
    std::string ma, ten, phongBan;
    std::cout << "\n--- THEM NHAN VIEN QUAN LY ---\n";
    std::cout << "Nhap ma NV: ";
    std::getline(std::cin, ma);
    std::cout << "Nhap ho ten: ";
    std::getline(std::cin, ten);
    std::cout << "Nhap phong ban: ";
    std::getline(std::cin, phongBan);
    double luongCB = nhapSoKhongAm("Nhap luong co ban: ");
    double phuCap  = nhapSoKhongAm("Nhap phu cap chuc vu: ");
    double thuong  = nhapSoKhongAm("Nhap thuong KPI: ");

    try {
        QuanLy* ql = new QuanLy(ma, ten, phongBan, luongCB, phuCap, thuong);
        if (qlns.themNhanVien(ql)) {
            std::cout << "=> Them Quan ly thanh cong!\n";
        } else {
            std::cout << "=> [!] Ma nhan vien da ton tai, khong the them!\n";
            delete ql;
        }
    } catch (const std::exception& e) {
        std::cout << "=> Loi: " << e.what() << "\n";
    }
}

void menuFileCSV(QuanLyNhanSu& qlns) {
    int chon;
    std::string tenFile;
    std::cout << "\n--- LUU / DOC FILE CSV (TV5) ---\n";
    std::cout << "1. Luu danh sach ra file CSV\n";
    std::cout << "2. Doc danh sach tu file CSV\n";
    std::cout << "Chon: ";
    if (!(std::cin >> chon)) {
        clearInput();
        std::cout << "[!] Lua chon khong hop le!\n";
        return;
    }
    clearInput();

    std::cout << "Nhap ten file (vd: nhansu.csv): ";
    std::getline(std::cin, tenFile);

    if (chon == 1) {
        if (qlns.luuFileCSV(tenFile))
            std::cout << "=> Luu file thanh cong: " << tenFile << "\n";
        else
            std::cout << "=> [!] Khong the luu file!\n";
    } else if (chon == 2) {
        if (qlns.docFileCSV(tenFile))
            std::cout << "=> Doc file thanh cong: " << tenFile << "\n";
        else
            std::cout << "=> [!] Khong the doc file!\n";
    } else {
        std::cout << "[!] Lua chon khong hop le!\n";
    }
}

int main() {
    QuanLyNhanSu qlns;
    qlns.taoDuLieuMau();

    int choice = -1;
    do {
        std::cout << "\n=== QUAN LY NHAN SU & TINH LUONG ===\n";
        std::cout << "1. Hien thi tat ca nhan vien\n";
        std::cout << "2. Them nhan vien moi\n";
        std::cout << "3. Sap xep danh sach (TV2)\n";
        std::cout << "4. Tim kiem & Loc (TV3)\n";
        std::cout << "5. Thong ke & Bao cao luong (TV4)\n";
        std::cout << "6. Luu / Doc file CSV (TV5)\n";
        std::cout << "0. Thoat\n";
        std::cout << "Chon chuc nang: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Vui long nhap so!\n";
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                qlns.hienThiTatCa();
                break;
            case 2:
                menuThemQuanLy(qlns);
                break;
            case 6:
                menuFileCSV(qlns);
                break;
            case 0:
                std::cout << "Tam biet!\n";
                break;
            default:
                std::cout << "Chuc nang dang duoc phat trien.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
```[cite: 8, 9]
