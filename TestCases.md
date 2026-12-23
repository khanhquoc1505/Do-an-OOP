# D4 - Bảng kịch bản kiểm thử (đã chạy thực tế, build với -fsanitize=address,undefined: không lỗi, không rò rỉ)

| # | Loại | Thao tác | Kết quả mong đợi | Kết quả thực tế |
|---|------|----------|------------------|-----------------|
| 1 | Hợp lệ | Thêm đồ uống mã mới hợp lệ | Thêm thành công | Đạt |
| 2 | Sai | Thêm sản phẩm trùng mã `DU01` | Từ chối "Trung ma san pham" | Đạt |
| 3 | Sai | Thêm sản phẩm giá = -5 | Từ chối "Gia ban phai > 0" | Đạt |
| 4 | Sai | Đồ gia dụng khuyến mãi 80% | Từ chối "Khuyen mai phai trong [0, 50] %" | Đạt |
| 5 | Biên | Mua 999 khi tồn còn 90 | Từ chối "Khong du ton kho (con 90)" | Đạt |
| 6 | Hợp lệ | Thêm 10 DU01, 2 TP01, 3 GD01 vào HD001 rồi thanh toán | Tổng = 2.765.500 | Đạt |
| 7 | Sai | Thêm hàng vào hóa đơn đã thanh toán | Từ chối "Hoa don da dong" | Đạt |
| 8 | Sai | Thanh toán lại hóa đơn đã thanh toán | Từ chối | Đạt |
| 9 | Biên | Tạo HD002, thêm 2 GD02, hủy | Tồn kho GD02 được hoàn lại | Đạt |
| 10 | Đa hình | Hiển thị danh sách: cùng gọi `tinhDonGiaThucTe()` | DU01 8.800 (VAT 10%); TP01 76.500 (VAT 5% + phí); GD01 841.500 (KM 10% + VAT 10%) | Đạt |
| 11 | Sai | Nhập "abc" ở menu | Báo lỗi định dạng, không crash | Đạt |
| 12 | Hợp lệ | Thống kê doanh thu theo loại | Chỉ tính đơn đã thanh toán; đơn hủy không tính | Đạt |
