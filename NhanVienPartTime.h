// === TV3: Lop NhanVienPartTime ===
#ifndef NHANVIENPARTTIME_H
#define NHANVIENPARTTIME_H

#include "NhanVien.h"

// Class NhanVienPartTime ke thua public tu lop cha truu tuong NhanVien
class NhanVienPartTime : public NhanVien
{
private:
    // Dong goi (YC1): de thuoc tinh private de khong bi sua bua bai tu ben ngoai
    double soGioLam;   // So gio lam viec trong thang
    double donGiaGio;  // So tien tra cho 1 gio lam

public:
    // Ham khoi tao (Constructor) - goi khi tao moi 1 nhan vien Part-Time
    NhanVienPartTime(const std::string& maNV,
                     const std::string& hoTen,
                     const std::string& phongBan,
                     double soGioLam,
                     double donGiaGio);

    // Cac ham Getter (chi dung de doc/lay gia tri thuoc tinh, khong lam thay doi du lieu)
    double getSoGioLam() const;
    double getDonGiaGio() const;

    // Cac ham Setter (dung de cap nhat gia tri, co kiem tra dieu kien hop le YC1)
    bool setSoGioLam(double gio);
    bool setDonGiaGio(double donGia);

    // Cac ham ghi de (override) tu lop cha de the hien tinh Da hinh (YC3)
    double tinhLuong() const override;       // Tinh luong = soGioLam * donGiaGio
    std::string getLoaiNV() const override;  // Tra ve ten loai nhan vien: "Part-Time"
    void hienThi() const override;           // In thong tin nhan vien ra man hinh
    std::string toCSV() const override;      // Xuat dong CSV theo da hinh
};

#endif
