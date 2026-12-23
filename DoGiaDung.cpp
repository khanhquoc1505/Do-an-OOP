#include "DoGiaDung.h"
#include <stdexcept>

namespace { const double THUE_GIA_DUNG = 0.10; }

DoGiaDung::DoGiaDung(const std::string& ma, const std::string& ten, double gia, int ton,
                     int bh, double km)
    : SanPham(ma, ten, gia, ton), baoHanhThang(bh), khuyenMaiPhanTram(km) {
    if (bh < 0) throw std::invalid_argument("Bao hanh khong duoc am");
    if (km < 0 || km > 50) throw std::invalid_argument("Khuyen mai phai trong [0, 50] %");
}

double DoGiaDung::tinhDonGiaThucTe() const {
    return getGiaBan() * (1.0 - khuyenMaiPhanTram / 100.0) * (1.0 + THUE_GIA_DUNG);
}
std::string DoGiaDung::loaiSP() const { return "Do gia dung"; }
std::string DoGiaDung::thongTinThem() const {
    return "BH " + std::to_string(baoHanhThang) + " thang, KM " +
           std::to_string((int)khuyenMaiPhanTram) + "%, VAT 10%";
}
