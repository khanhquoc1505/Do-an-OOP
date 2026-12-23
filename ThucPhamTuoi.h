#pragma once
#include "SanPham.h"

// Thuc pham tuoi: VAT 5% + phi bao quan cho moi don vi
class ThucPhamTuoi : public SanPham {
private:
    std::string hanDung;
    double phiBaoQuan;   // >= 0, tinh tren moi don vi
public:
    ThucPhamTuoi(const std::string& ma, const std::string& ten, double gia, int ton,
                 const std::string& hanDung, double phiBaoQuan);
    double tinhDonGiaThucTe() const override;
    std::string loaiSP() const override;
    std::string thongTinThem() const override;
};
