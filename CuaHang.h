#pragma once
#include <map>
#include <string>
#include <vector>
#include "SanPham.h"
#include "HoaDon.h"

// Lop quan ly: so huu cac SanPham (qua con tro lop cha) va cac HoaDon.
class CuaHang {
private:
    std::vector<SanPham*> dsSanPham;   // da hinh: tro toi DoUong / ThucPhamTuoi / DoGiaDung
    std::vector<HoaDon> dsHoaDon;
    int demHD;

    HoaDon* timDon(const std::string& maHD);
public:
    CuaHang();
    ~CuaHang();                                  // delete tung san pham
    CuaHang(const CuaHang&) = delete;            // cam sao chep (tranh delete 2 lan)
    CuaHang& operator=(const CuaHang&) = delete;

    // ----- San pham -----
    bool themSanPham(SanPham* sp, std::string& loi);   // nhan quyen so huu; that bai thi tu delete
    SanPham* timTheoMa(const std::string& ma) const;
    bool nhapHang(const std::string& ma, int soLuong, std::string& loi);
    const std::vector<SanPham*>& getDanhSach() const { return dsSanPham; }

    // ----- Chuc nang mo rong: tim kiem / loc / sap xep -----
    std::vector<const SanPham*> timTheoTen(const std::string& tuKhoa) const;
    std::vector<const SanPham*> locTheoGia(double tu, double den) const;   // theo gia thuc te
    std::vector<const SanPham*> locTheoLoai(const std::string& loai) const;
    void sapXepTheoGia(bool tang);

    // ----- Don hang -----
    std::string taoDonHang();
    bool themVaoDon(const std::string& maHD, const std::string& maSP, int soLuong, std::string& loi);
    bool thanhToanDon(const std::string& maHD, std::string& loi);
    bool huyDon(const std::string& maHD, std::string& loi);
    const HoaDon* xemDon(const std::string& maHD) const;
    const std::vector<HoaDon>& getDanhSachDon() const { return dsHoaDon; }
    bool xuatHoaDon(const std::string& maHD, const std::string& tenFile, std::string& loi) const;

    // ----- Chuc nang mo rong: thong ke -----
    std::map<std::string, double> doanhThuTheoLoai() const;   // chi tinh don DA THANH TOAN
    double tongDoanhThu() const;

    void khoiTaoDuLieuMau();
};
