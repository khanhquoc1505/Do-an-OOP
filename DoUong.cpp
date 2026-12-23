#include "DoUong.h"
#include <stdexcept>

namespace { const double THUE_DO_UONG = 0.10; }

DoUong::DoUong(const std::string& ma, const std::string& ten, double gia, int ton, int dungTich)
    : SanPham(ma, ten, gia, ton), dungTichMl(dungTich) {
    if (dungTich <= 0) throw std::invalid_argument("Dung tich phai > 0");
}

double DoUong::tinhDonGiaThucTe() const { return getGiaBan() * (1.0 + THUE_DO_UONG); }
std::string DoUong::loaiSP() const { return "Do uong"; }
std::string DoUong::thongTinThem() const { return "Dung tich " + std::to_string(dungTichMl) + "ml, VAT 10%"; }
