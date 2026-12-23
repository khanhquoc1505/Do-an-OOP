#include "HoaDon.h"
#include "SanPham.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <ostream>

HoaDon::HoaDon(const std::string& ma) : maHD(ma), trangThai(TrangThai::MoiTao) {}

std::string HoaDon::tenTrangThai() const {
    switch (trangThai) {
        case TrangThai::MoiTao:      return "Moi tao";
        case TrangThai::DaThanhToan: return "Da thanh toan";
        default:                     return "Da huy";
    }
}

double HoaDon::tongTien() const {
    double tong = 0;
    for (const auto& d : dong) tong += d.thanhTien();
    return tong;
}

bool HoaDon::themDong(SanPham* sp, int soLuong, std::string& loi) {
    if (trangThai != TrangThai::MoiTao) { loi = "Hoa don da dong, khong the sua"; return false; }
    if (!sp)          { loi = "San pham khong ton tai"; return false; }
    if (soLuong <= 0) { loi = "So luong phai > 0"; return false; }
    if (!sp->giamTon(soLuong)) {
        loi = "Khong du ton kho (con " + std::to_string(sp->getTonKho()) + ")";
        return false;
    }
    for (auto& d : dong) {
        if (d.getMa() == sp->getMa()) { d.congThem(soLuong); return true; }
    }
    dong.push_back(ChiTietHoaDon(sp, soLuong));
    return true;
}

bool HoaDon::thanhToan(std::string& loi) {
    if (trangThai != TrangThai::MoiTao) { loi = "Hoa don khong o trang thai cho thanh toan"; return false; }
    if (dong.empty()) { loi = "Hoa don rong"; return false; }
    trangThai = TrangThai::DaThanhToan;
    return true;
}

bool HoaDon::huy(std::string& loi) {
    if (trangThai != TrangThai::MoiTao) { loi = "Chi huy duoc hoa don moi tao"; return false; }
    for (auto& d : dong) d.getSanPham()->nhapThem(d.getSoLuong());   // hoan kho
    trangThai = TrangThai::DaHuy;
    return true;
}

static void ghiHoaDon(std::ostream& os, const HoaDon& hd) {
    os << "HOA DON " << hd.getMa() << " [" << hd.tenTrangThai() << "]\n";
    os << std::left << std::setw(8) << "Ma" << std::setw(22) << "Ten" << std::right
       << std::setw(10) << "Don gia" << std::setw(6) << "SL" << std::setw(12) << "Thanh tien" << "\n";
    os << std::fixed << std::setprecision(0);
    for (const auto& d : hd.getDong()) {
        os << std::left << std::setw(8) << d.getMa() << std::setw(22) << d.getTen() << std::right
           << std::setw(10) << d.getDonGia() << std::setw(6) << d.getSoLuong()
           << std::setw(12) << d.thanhTien() << "\n";
    }
    os << "TONG CONG: " << hd.tongTien() << "\n";
}

void HoaDon::hienThi() const { ghiHoaDon(std::cout, *this); }

bool HoaDon::xuatFile(const std::string& tenFile) const {
    std::ofstream f(tenFile);
    if (!f) return false;
    ghiHoaDon(f, *this);
    return true;
}
