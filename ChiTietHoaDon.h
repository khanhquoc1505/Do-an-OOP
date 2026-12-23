#pragma once
#include <string>

class SanPham;

// Mot dong trong hoa don. Luu "anh chup" don gia luc mua de hoa don khong doi khi gia thay doi.
class ChiTietHoaDon {
private:
    SanPham* sp;          // Association: khong so huu san pham
    std::string maSP, tenSP, loai;
    int soLuong;
    double donGia;
public:
    ChiTietHoaDon(SanPham* sp, int soLuong);
    void congThem(int n);
    double thanhTien() const { return donGia * soLuong; }
    SanPham* getSanPham() const { return sp; }
    const std::string& getMa() const { return maSP; }
    const std::string& getTen() const { return tenSP; }
    const std::string& getLoai() const { return loai; }
    int getSoLuong() const { return soLuong; }
    double getDonGia() const { return donGia; }
};
