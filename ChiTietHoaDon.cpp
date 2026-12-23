#include "ChiTietHoaDon.h"
#include "SanPham.h"
#include <stdexcept>

ChiTietHoaDon::ChiTietHoaDon(SanPham* p, int sl) : sp(p), soLuong(sl) {
    if (!p) throw std::invalid_argument("San pham null");
    if (sl <= 0) throw std::invalid_argument("So luong phai > 0");
    maSP = p->getMa();
    tenSP = p->getTen();
    loai = p->loaiSP();                 // da hinh
    donGia = p->tinhDonGiaThucTe();     // da hinh
}

void ChiTietHoaDon::congThem(int n) { if (n > 0) soLuong += n; }
