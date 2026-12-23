#pragma once
#include "SanPham.h"

// Do uong: chiu VAT 10%
class DoUong : public SanPham {
private:
    int dungTichMl;   // > 0
public:
    DoUong(const std::string& ma, const std::string& ten, double gia, int ton, int dungTichMl);
    double tinhDonGiaThucTe() const override;
    std::string loaiSP() const override;
    std::string thongTinThem() const override;
};
