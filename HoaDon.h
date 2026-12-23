#pragma once
#include <string>
#include <vector>
#include "ChiTietHoaDon.h"

enum class TrangThai { MoiTao, DaThanhToan, DaHuy };

// Composition: HoaDon CHUA danh sach ChiTietHoaDon (huy hoa don thi chi tiet mat theo)
class HoaDon {
private:
    std::string maHD;
    std::vector<ChiTietHoaDon> dong;
    TrangThai trangThai;
public:
    explicit HoaDon(const std::string& ma);

    const std::string& getMa() const { return maHD; }
    TrangThai getTrangThai() const { return trangThai; }
    std::string tenTrangThai() const;
    const std::vector<ChiTietHoaDon>& getDong() const { return dong; }
    double tongTien() const;

    // Cac thao tac nghiep vu: sai thi tra ve false va ghi ly do vao 'loi'
    bool themDong(SanPham* sp, int soLuong, std::string& loi);  // tru ton kho ngay
    bool thanhToan(std::string& loi);                           // sau do KHONG sua duoc nua
    bool huy(std::string& loi);                                 // hoan lai ton kho

    void hienThi() const;
    bool xuatFile(const std::string& tenFile) const;
};
