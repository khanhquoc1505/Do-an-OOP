#include "SanPham.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

SanPham::SanPham(const std::string& maMoi, const std::string& tenMoi, double giaMoi, int tonMoi)
    : maSP(maMoi), ten(tenMoi), giaBan(giaMoi), tonKho(tonMoi) {
    if (maMoi.empty())  throw std::invalid_argument("Ma san pham khong duoc rong");
    if (tenMoi.empty()) throw std::invalid_argument("Ten san pham khong duoc rong");
    if (giaMoi <= 0)    throw std::invalid_argument("Gia ban phai > 0");
    if (tonMoi < 0)     throw std::invalid_argument("Ton kho khong duoc am");
}

bool SanPham::capNhatGia(double giaMoi) {
    if (giaMoi <= 0) return false;
    giaBan = giaMoi;
    return true;
}

bool SanPham::nhapThem(int soLuong) {
    if (soLuong <= 0) return false;
    tonKho += soLuong;
    return true;
}

bool SanPham::giamTon(int soLuong) {
    if (soLuong <= 0 || soLuong > tonKho) return false;
    tonKho -= soLuong;
    return true;
}

void SanPham::inTieuDe() {
    std::cout << std::left << std::setw(8) << "Ma" << std::setw(22) << "Ten"
              << std::setw(14) << "Loai" << std::right << std::setw(10) << "Gia goc"
              << std::setw(6) << "Ton" << std::setw(12) << "Gia thuc te"
              << "  Thong tin them\n";
    std::cout << std::string(90, '-') << "\n";
}

void SanPham::hienThi() const {
    std::cout << std::left << std::setw(8) << maSP << std::setw(22) << ten
              << std::setw(14) << loaiSP() << std::right << std::fixed << std::setprecision(0)
              << std::setw(10) << giaBan << std::setw(6) << tonKho
              << std::setw(12) << tinhDonGiaThucTe() << "  " << thongTinThem() << "\n";
}
