# Đồ án OOP - Chủ đề 4: Cửa hàng & Đơn hàng
Biên dịch: `g++ -std=c++17 -Wall -Wextra *.cpp -o cuahang`  (chạy: `./cuahang`)

## Cây lớp
- SanPham (abstract) -> DoUong, ThucPhamTuoi, DoGiaDung   (YC3: virtual/override/virtual destructor)
- CuaHang (quản lý, sở hữu vector<SanPham*>) *-- HoaDon *-- ChiTietHoaDon   (YC2)
- Đóng gói + kiểm tra dữ liệu: constructor ném invalid_argument, hàm cập nhật trả false (YC1)

## Gợi ý phân công (5 người)
| TV | Lớp sở hữu | Chức năng mở rộng |
|----|-----------|-------------------|
| 1 | SanPham + DoUong | Tìm kiếm / lọc (timTheoMa, timTheoTen, locTheoLoai) |
| 2 | ThucPhamTuoi + ChiTietHoaDon | Sắp xếp + lọc theo giá |
| 3 | DoGiaDung + HoaDon | Xuất hóa đơn ra file |
| 4 | CuaHang (sản phẩm, nhập hàng) | Thống kê doanh thu theo loại |
| 5 | CuaHang (đơn hàng) + main.cpp (menu) | Dữ liệu mẫu + kiểm thử |
