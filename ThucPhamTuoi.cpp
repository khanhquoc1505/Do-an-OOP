#include "ThucPhamTuoi.h"
#include <stdexcept>

namespace { const double THUE_THUC_PHAM = 0.05; }

ThucPhamTuoi::ThucPhamTuoi(const std::string& ma, const std::string& ten, double gia, int ton,
                           const std::string& hd, double phi)
    : SanPham(ma, ten, gia, ton), hanDung(hd), phiBaoQuan(phi) {
    if (hd.empty()) throw std::invalid_argument("Han dung khong duoc rong");
    if (phi < 0)    throw std::invalid_argument("Phi bao quan khong duoc am");
}

double ThucPhamTuoi::tinhDonGiaThucTe() const {
    return getGiaBan() * (1.0 + THUE_THUC_PHAM) + phiBaoQuan;
}
std::string ThucPhamTuoi::loaiSP() const { return "Thuc pham tuoi"; }
std::string ThucPhamTuoi::thongTinThem() const {
    return "HSD " + hanDung + ", phi bao quan " + std::to_string((long long)phiBaoQuan) + "/sp, VAT 5%";
}
