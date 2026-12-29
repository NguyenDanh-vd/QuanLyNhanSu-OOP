// === TV1: Lop cha truu tuong NhanVien ===
#ifndef NHANVIEN_H
#define NHANVIEN_H
#include <string>
#include <iostream>

class NhanVien {
protected:
    std::string maNV;
    std::string hoTen;
    std::string phongBan;

public:
    // Constructor & Virtual Destructor (bat buoc cho da hinh)
    NhanVien(const std::string& maNV, const std::string& hoTen, const std::string& phongBan);
    virtual ~NhanVien() = default;

    // Getter (danh dau const)
    std::string getMaNV() const;
    std::string getHoTen() const;
    std::string getPhongBan() const;

    // Ham kiem tra du lieu hop le (YC1)
    bool setHoTen(const std::string& tenMoi);
    bool setPhongBan(const std::string& pbMoi);

    // Cac ham ao / thuan ao cho Da hinh (YC3)
    virtual double tinhLuong() const = 0;          // Lop con BAT BUOC override
    virtual std::string getLoaiNV() const = 0;     // Tra ve: "Full-Time", "Part-Time", ...
    virtual void hienThi() const;                  // Lop con co the override bo sung
    virtual std::string toCSV() const = 0;         // Xuat 1 dong CSV theo da hinh
};

#endif // NHANVIEN_H
