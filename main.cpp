// === TV1: Giao dien Menu Console (Tich hop chuc nang TV1-TV5) ===
#include <cctype>
#include <iostream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <string>
#include "QuanLyNhanSu.h"
#include "NhanVienFullTime.h"
#include "NhanVienPartTime.h"
#include "NhanVienKinhDoanh.h"
#include "QuanLy.h"

using namespace std;

static bool laChuoiRong(const string& s) {
    for (unsigned char c : s) {
        if (!isspace(c)) return false;
    }
    return true;
}

static string nhapChuoiKhongRong(const string& thongBao) {
    string s;
    while (true) {
        cout << thongBao;
        if (!getline(cin, s)) return "";
        if (!laChuoiRong(s)) return s;
        cout << "Khong duoc de trong! Vui long nhap lai.\n";
    }
}

static int nhapSoNguyen(const string& thongBao) {
    int val;
    while (true) {
        cout << thongBao;
        if (cin >> val) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        if (cin.eof()) return 0;
        cout << "Gia tri khong hop le! Vui long nhap so nguyen.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

static double nhapSoThuc(const string& thongBao) {
    double val;
    while (true) {
        cout << thongBao;
        if (cin >> val) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        if (cin.eof()) return 0.0;
        cout << "Gia tri khong hop le! Vui long nhap so.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    QuanLyNhanSu qlns;
    qlns.taoDuLieuMau();

    int choice;
    do {
        cout << "\n=== QUAN LY NHAN SU & TINH LUONG ===\n";
        cout << "1. Hien thi tat ca nhan vien\n";
        cout << "2. Them nhan vien moi\n";
        cout << "3. Sap xep danh sach\n";
        cout << "4. Tim kiem & Loc\n";
        cout << "5. Thong ke & Bao cao luong\n";
        cout << "6. Luu / Doc file CSV\n";
        cout << "0. Thoat\n";
        choice = nhapSoNguyen("Chon chuc nang: ");

        switch (choice) {
            case 1: // TV1: Hien thi tat ca nhan vien
                qlns.hienThiTatCa();
                break;

            case 2: { // TV1: Them nhan vien moi (du 4 loai)
                cout << "\n--- THEM NHAN VIEN MOI ---\n";
                cout << "1. Full-Time\n";
                cout << "2. Part-Time\n";
                cout << "3. Kinh Doanh\n";
                cout << "4. Quan Ly\n";
                int loai = nhapSoNguyen("Chon loai nhan vien: ");

                if (loai < 1 || loai > 4) {
                    cout << "Lua chon khong hop le!\n";
                    break;
                }

                string ma = nhapChuoiKhongRong("Nhap ma NV: ");
                string ten = nhapChuoiKhongRong("Nhap ho ten: ");
                string phongBan = nhapChuoiKhongRong("Nhap phong ban: ");

                NhanVien* nv = nullptr;

                try {
                    if (loai == 1) {
                        double luongCB, phuCap;
                        int soNgayNghi;
                        do {
                            luongCB = nhapSoThuc("Nhap luong co ban (> 0): ");
                        } while (luongCB <= 0);
                        do {
                            phuCap = nhapSoThuc("Nhap phu cap (>= 0): ");
                        } while (phuCap < 0);
                        do {
                            soNgayNghi = nhapSoNguyen("Nhap so ngay nghi (0-26): ");
                        } while (soNgayNghi < 0 || soNgayNghi > 26);

                        nv = new NhanVienFullTime(ma, ten, phongBan, luongCB, phuCap, soNgayNghi);
                    } else if (loai == 2) {
                        double soGioLam, donGiaGio;
                        do {
                            soGioLam = nhapSoThuc("Nhap so gio lam (>= 0): ");
                        } while (soGioLam < 0);
                        do {
                            donGiaGio = nhapSoThuc("Nhap don gia gio (> 0): ");
                        } while (donGiaGio <= 0);

                        nv = new NhanVienPartTime(ma, ten, phongBan, soGioLam, donGiaGio);
                    } else if (loai == 3) {
                        double luongCB, doanhSo, hoaHong;
                        do {
                            luongCB = nhapSoThuc("Nhap luong co ban (> 0): ");
                        } while (luongCB <= 0);
                        do {
                            doanhSo = nhapSoThuc("Nhap doanh so (>= 0): ");
                        } while (doanhSo < 0);
                        do {
                            hoaHong = nhapSoThuc("Nhap phan tram hoa hong (0-100): ");
                        } while (hoaHong < 0 || hoaHong > 100);

                        nv = new NhanVienKinhDoanh(ma, ten, phongBan, luongCB, doanhSo, hoaHong);
                    } else if (loai == 4) {
                        double luongCB, phuCap, thuong;
                        do {
                            luongCB = nhapSoThuc("Nhap luong co ban (> 0): ");
                        } while (luongCB <= 0);
                        do {
                            phuCap = nhapSoThuc("Nhap phu cap chuc vu (>= 0): ");
                        } while (phuCap < 0);
                        do {
                            thuong = nhapSoThuc("Nhap thuong KPI (>= 0): ");
                        } while (thuong < 0);

                        nv = new QuanLy(ma, ten, phongBan, luongCB, phuCap, thuong);
                    }
                } catch (const invalid_argument& e) {
                    cout << "=> Du lieu khong hop le: " << e.what() << "\n";
                    break;
                }

                if (qlns.themNhanVien(nv)) {
                    cout << "=> Them nhan vien thanh cong!\n";
                } else {
                    cout << "=> Ma nhan vien da ton tai hoac khong hop le, khong the them!\n";
                }
                break;
            }

            case 3: { // TV2: Sap xep danh sach
                cout << "\n--- SAP XEP DANH SACH ---\n";
                cout << "1. Sap xep theo luong giam dan\n";
                cout << "2. Sap xep theo ten\n";
                int chon = nhapSoNguyen("Chon: ");

                if (chon == 1) {
                    qlns.sapXepTheoLuongGiamDan();
                    qlns.hienThiTatCa();
                } else if (chon == 2) {
                    qlns.sapXepTheoTen();
                    qlns.hienThiTatCa();
                } else {
                    cout << "Lua chon khong hop le!\n";
                }
                break;
            }

            case 4: { // TV3: Tim kiem & Loc
                cout << "\n--- TIM KIEM & LOC ---\n";
                cout << "1. Tim theo ma NV\n";
                cout << "2. Tim theo ten\n";
                cout << "3. Loc theo loai NV\n";
                cout << "4. Loc theo khoang luong\n";
                int chon = nhapSoNguyen("Chon: ");

                if (chon == 1) {
                    string ma;
                    cout << "Nhap ma NV: ";
                    getline(cin, ma);
                    qlns.timTheoMa(ma);
                } else if (chon == 2) {
                    string tuKhoa;
                    cout << "Nhap ten can tim: ";
                    getline(cin, tuKhoa);
                    qlns.timTheoTen(tuKhoa);
                } else if (chon == 3) {
                    string loai;
                    cout << "Nhap loai NV (Full-Time / Part-Time / Kinh Doanh / QuanLy): ";
                    getline(cin, loai);
                    qlns.locTheoLoai(loai);
                } else if (chon == 4) {
                    double luongMin = nhapSoThuc("Nhap luong toi thieu: ");
                    double luongMax = nhapSoThuc("Nhap luong toi da: ");
                    qlns.locTheoKhoangLuong(luongMin, luongMax);
                } else {
                    cout << "Lua chon khong hop le!\n";
                }
                break;
            }

            case 5: { // TV4: Thong ke & Bao cao luong
                cout << "\n--- THONG KE & BAO CAO LUONG ---\n";
                cout << "1. Tinh tong quy luong\n";
                cout << "2. Thong ke luong theo loai\n";
                cout << "3. Hien thi luong cao nhat & thap nhat\n";
                int chon = nhapSoNguyen("Chon: ");

                if (chon == 1) {
                    cout << fixed << setprecision(0)
                         << "=> Tong quy luong: " << qlns.tinhTongQuyLuong() << " VND\n";
                } else if (chon == 2) {
                    qlns.thongKeLuongTheoLoai();
                } else if (chon == 3) {
                    qlns.hienThiLuongCaoNhatThapNhat();
                } else {
                    cout << "Lua chon khong hop le!\n";
                }
                break;
            }

            case 6: { // TV5: Luu / Doc file CSV
                string tenFile;
                cout << "\n--- LUU / DOC FILE CSV ---\n";
                cout << "1. Luu danh sach ra file CSV\n";
                cout << "2. Doc danh sach tu file CSV\n";
                int chon = nhapSoNguyen("Chon: ");

                cout << "Nhap ten file (vd: nhansu.csv): ";
                getline(cin, tenFile);

                if (chon == 1) {
                    if (qlns.luuFileCSV(tenFile))
                        cout << "=> Luu file thanh cong!\n";
                    else
                        cout << "=> Khong the luu file!\n";
                } else if (chon == 2) {
                    if (qlns.docFileCSV(tenFile))
                        cout << "=> Doc file thanh cong!\n";
                    else
                        cout << "=> Khong the doc file!\n";
                } else {
                    cout << "Lua chon khong hop le!\n";
                }
                break;
            }

            case 0:
                cout << "Tam biet!\n";
                break;

            default:
                cout << "Lua chon khong hop le!\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
