#ifndef QLNS_H
#define QLNS_H
#include <vector>
#include <string>
#include "NhanVien.h"

class QuanLyNhanSu {
private:
    std::vector<NhanVien*> danhSach;

    // Ham ho tro kiem tra trung ma (YC1)
    bool tonTaiMaNV(const std::string& maNV) const;

public:
    ~QuanLyNhanSu(); // Giai phong bo nho dong (delete tung NhanVien*)

    // === TV1: Core & Du lieu mau ===
    bool themNhanVien(NhanVien* nv);
    void hienThiTatCa() const;
    void taoDuLieuMau(); // Tao san 5-10 nhan vien thuoc du 4 loai de demo

    // === TV2: Sap xep danh sach ===
    void sapXepTheoLuongGiamDan();
    void sapXepTheoTen();

    // === TV3: Tim kiem & Loc ===
    void timTheoMa(const std::string& maNV) const;
    void timTheoTen(const std::string& tuKhoa) const;
    void locTheoLoai(const std::string& loaiNV) const;

// === TV3: Bo sung loc theo khoang luong ===
    // TV3 bắt đầu
    void locTheoKhoangLuong(double luongMin, double luongMax) const;
    // Cấm xóa của bố

    // === TV4: Thong ke & Bao cao (Dung da hinh, khong if/switch theo loai) ===
    double tinhTongQuyLuong() const;
    void thongKeLuongTheoLoai() const;
    void hienThiLuongCaoNhatThapNhat() const;

    // === TV5: Doc / Ghi file ===
    bool luuFileCSV(const std::string& tenFile) const;
    bool docFileCSV(const std::string& tenFile);
};

#endif // QLNS_H
