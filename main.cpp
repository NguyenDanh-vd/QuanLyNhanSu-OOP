#include <iostream>
#include <iomanip>
#include <string>
#include "QuanLyNhanSu.h"
#include "NhanVienFullTime.h"
#include "NhanVienPartTime.h"
#include "NhanVienKinhDoanh.h"
#include "QuanLy.h"

using namespace std;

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
        cout << "Chon chuc nang: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                qlns.hienThiTatCa();
                break;

            case 2: {
                int loai;
                cout << "\n--- THEM NHAN VIEN MOI ---\n";
                cout << "1. Full-Time\n";
                cout << "2. Part-Time\n";
                cout << "3. Kinh Doanh\n";
                cout << "4. Quan Ly\n";
                cout << "Chon loai nhan vien: ";
                cin >> loai;
                cin.ignore();

                if (loai < 1 || loai > 4) {
                    cout << "Lua chon khong hop le!\n";
                    break;
                }

                string ma, ten, phongBan;
                cout << "Nhap ma NV: ";
                getline(cin, ma);
                cout << "Nhap ho ten: ";
                getline(cin, ten);
                cout << "Nhap phong ban: ";
                getline(cin, phongBan);

                NhanVien* nv = nullptr;

                if (loai == 1) {
                    double luongCB, phuCap;
                    int soNgayNghi;
                    do {
                        cout << "Nhap luong co ban (> 0): ";
                        cin >> luongCB;
                    } while (luongCB <= 0);
                    do {
                        cout << "Nhap phu cap (>= 0): ";
                        cin >> phuCap;
                    } while (phuCap < 0);
                    do {
                        cout << "Nhap so ngay nghi (0-26): ";
                        cin >> soNgayNghi;
                    } while (soNgayNghi < 0 || soNgayNghi > 26);

                    nv = new NhanVienFullTime(ma, ten, phongBan, luongCB, phuCap, soNgayNghi);
                } else if (loai == 2) {
                    double soGioLam, donGiaGio;
                    do {
                        cout << "Nhap so gio lam (>= 0): ";
                        cin >> soGioLam;
                    } while (soGioLam < 0);
                    do {
                        cout << "Nhap don gia gio (> 0): ";
                        cin >> donGiaGio;
                    } while (donGiaGio <= 0);

                    nv = new NhanVienPartTime(ma, ten, phongBan, soGioLam, donGiaGio);
                } else if (loai == 3) {
                    double luongCB, doanhSo, hoaHong;
                    do {
                        cout << "Nhap luong co ban (> 0): ";
                        cin >> luongCB;
                    } while (luongCB <= 0);
                    do {
                        cout << "Nhap doanh so (>= 0): ";
                        cin >> doanhSo;
                    } while (doanhSo < 0);
                    do {
                        cout << "Nhap phan tram hoa hong (0-100): ";
                        cin >> hoaHong;
                    } while (hoaHong < 0 || hoaHong > 100);

                    nv = new NhanVienKinhDoanh(ma, ten, phongBan, luongCB, doanhSo, hoaHong);
                } else if (loai == 4) {
                    double luongCB, phuCap, thuong;
                    do {
                        cout << "Nhap luong co ban (> 0): ";
                        cin >> luongCB;
                    } while (luongCB <= 0);
                    do {
                        cout << "Nhap phu cap chuc vu (>= 0): ";
                        cin >> phuCap;
                    } while (phuCap < 0);
                    do {
                        cout << "Nhap thuong KPI (>= 0): ";
                        cin >> thuong;
                    } while (thuong < 0);

                    nv = new QuanLy(ma, ten, phongBan, luongCB, phuCap, thuong);
                }

                if (qlns.themNhanVien(nv)) {
                    cout << "=> Them nhan vien thanh cong!\n";
                } else {
                    cout << "=> Ma nhan vien da ton tai, khong the them!\n";
                }
                break;
            }

            case 3: {
                int chon;
                cout << "\n--- SAP XEP DANH SACH ---\n";
                cout << "1. Sap xep theo luong giam dan\n";
                cout << "2. Sap xep theo ten\n";
                cout << "Chon: ";
                cin >> chon;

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

            case 4: {
                int chon;
                cout << "\n--- TIM KIEM & LOC ---\n";
                cout << "1. Tim theo ma NV\n";
                cout << "2. Tim theo ten\n";
                cout << "3. Loc theo loai NV\n";
                cout << "4. Loc theo khoang luong\n";
                cout << "Chon: ";
                cin >> chon;
                cin.ignore();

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
                    double luongMin, luongMax;
                    cout << "Nhap luong toi thieu: ";
                    cin >> luongMin;
                    cout << "Nhap luong toi da: ";
                    cin >> luongMax;
                    qlns.locTheoKhoangLuong(luongMin, luongMax);
                } else {
                    cout << "Lua chon khong hop le!\n";
                }
                break;
            }

            case 5: {
                int chon;
                cout << "\n--- THONG KE & BAO CAO LUONG ---\n";
                cout << "1. Tinh tong quy luong\n";
                cout << "2. Thong ke luong theo loai\n";
                cout << "3. Hien thi luong cao nhat & thap nhat\n";
                cout << "Chon: ";
                cin >> chon;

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

            case 6: {
                int chon;
                string tenFile;
                cout << "\n--- LUU / DOC FILE CSV ---\n";
                cout << "1. Luu danh sach ra file CSV\n";
                cout << "2. Doc danh sach tu file CSV\n";
                cout << "Chon: ";
                cin >> chon;
                cin.ignore();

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
