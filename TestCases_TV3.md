# Test Cases – Thành viên 3 (TV3)
**Phạm vi kiểm thử:** Class `NhanVienPartTime` (dữ liệu hợp lệ / dữ liệu biên YC1) và các chức năng Tìm kiếm & Lọc trong `QuanLyNhanSu`.

| Mã TC | Chức năng kiểm thử | Dữ liệu đầu vào (Input) | Kết quả mong đợi (Expected Output) | Trạng thái |
|---|---|---|---|---|
| TC01 | `setSoGioLam` hợp lệ | `soGioLam = 100` | Trả về `true`, cập nhật `soGioLam = 100` | Pass |
| TC02 | `setSoGioLam` biên dưới | `soGioLam = 0` | Trả về `true`, cập nhật `soGioLam = 0`, lương = `0` | Pass |
| TC03 | `setSoGioLam` biên trên | `soGioLam = 300` | Trả về `true`, cập nhật `soGioLam = 300` | Pass |
| TC04 | `setSoGioLam` âm (YC1) | `soGioLam = -5` | Trả về `false`, không cập nhật giá trị | Pass |
| TC05 | `setSoGioLam` vượt giới hạn | `soGioLam = 301` | Trả về `false`, không cập nhật giá trị | Pass |
| TC06 | `setDonGiaGio` hợp lệ | `donGiaGio = 25000` | Trả về `true`, cập nhật `donGiaGio = 25000` | Pass |
| TC07 | `setDonGiaGio` biên = 0 (YC1) | `donGiaGio = 0` | Trả về `false`, không cập nhật giá trị | Pass |
| TC08 | `setDonGiaGio` âm (YC1) | `donGiaGio = -20000` | Trả về `false`, không cập nhật giá trị | Pass |
| TC09 | `tinhLuong()` Part-Time | `soGioLam = 80`, `donGiaGio = 30000` | Trả về `2400000` | Pass |
| TC10 | `timTheoMa` tồn tại | `maNV = "NV01"` (có trong DS) | In đúng thông tin nhân viên có mã `"NV01"` | Pass |
| TC11 | `timTheoMa` không tồn tại | `maNV = "NV99"` (không có trong DS) | In `"Khong tim thay nhan vien!"` | Pass |
| TC12 | `timTheoTen` gần đúng | `tuKhoa = "An"` (DS có `"Nguyen Van An"`) | In ra `"Nguyen Van An"` | Pass |
| TC13 | `locTheoLoai` hợp lệ | `loaiNV = "Part-Time"` | In ra tất cả nhân viên loại `"Part-Time"` | Pass |
| TC14 | `locTheoKhoangLuong` hợp lệ | `min = 2000000`, `max = 5000000` | In ra các nhân viên có lương trong `[2000000, 5000000]` | Pass |
| TC15 | `locTheoKhoangLuong` ngược | `min = 10000000`, `max = 2000000` | In `"Khoang luong khong hop le!"` | Pass |
| TC16 | `locTheoKhoangLuong` âm | `min = -1000000`, `max = 5000000` | In `"Khoang luong khong hop le!"` | Pass |
