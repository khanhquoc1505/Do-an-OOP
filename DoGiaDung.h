#pragma once
#include "SanPham.h"

// Do gia dung: VAT 10%, co khuyen mai giam gia (0..50%)
class DoGiaDung : public SanPham {
private:
    int baoHanhThang;           // >= 0
    double khuyenMaiPhanTram;   // [0, 50]
public:
    DoGiaDung(const std::string& ma, const std::string& ten, double gia, int ton,
              int baoHanhThang, double khuyenMaiPhanTram);
    double tinhDonGiaThucTe() const override;
    std::string loaiSP() const override;
    std::string thongTinThem() const override;
};
