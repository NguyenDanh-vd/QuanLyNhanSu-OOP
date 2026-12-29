// === TV2: Lop NhanVienFullTime ===
#ifndef NVFT_H
#define NVFT_H

#include "NhanVien.h"

// Class NhanVienFullTime ke thua public tu lop cha truu tuong NhanVien
class NhanVienFullTime : public NhanVien
{
private:
    // Dong goi (YC1): thuoc tinh private, ben ngoai khong sua truc tiep duoc
    double luongCoBan;  // Luong mot thang neu di lam du cong
    double phuCap;      // Gom tien com, chuyen can va phu cap khac
    int soNgayNghi;     // So ngay nghi trong thang
    static const int NGAY_CONG_CHUAN = 26;  // Dung chung cho moi nhan vien Full-Time

public:
    // Ham khoi tao (Constructor)
    NhanVienFullTime(const std::string& maNV,
                     const std::string& hoTen,
                     const std::string& phongBan,
                     double luongCoBan,
                     double phuCap,
                     int soNgayNghi);

    // Cac ham Getter (chi doc gia tri)
    double getLuongCoBan() const;
    double getPhuCap() const;
    int getSoNgayNghi() const;

    // Cac ham Setter (co kiem tra hop le, sai thi tra ve false)
    bool setLuongCoBan(double luong);
    bool setPhuCap(double tien);
    bool setSoNgayNghi(int soNgay);

    // Cac ham ghi de (override) tu lop cha (YC3 - Da hinh)
    double tinhLuong() const override;
    std::string getLoaiNV() const override;
    void hienThi() const override;
    std::string toCSV() const override;
};

#endif
