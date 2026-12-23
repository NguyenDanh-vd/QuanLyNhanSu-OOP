#include <iostream>
#include "QuanLyNhanSu.h"

// TODO (TV5): Xay dung menu Console goi cac ham cua QuanLyNhanSu.
// Khong viet logic tinh toan/kiem tra trung ma truc tiep trong main().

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

        switch (choice) {
            case 1:
                qlns.hienThiTatCa();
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
