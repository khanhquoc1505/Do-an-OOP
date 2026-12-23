#include "CuaHang.h"
#include "DoUong.h"
#include "ThucPhamTuoi.h"
#include "DoGiaDung.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

static std::string thuong(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
    return s;
}

CuaHang::CuaHang() : demHD(0) {}

CuaHang::~CuaHang() {
    for (SanPham* sp : dsSanPham) delete sp;   // virtual destructor -> huy dung lop con
    dsSanPham.clear();
}

bool CuaHang::themSanPham(SanPham* sp, std::string& loi) {
    if (!sp) { loi = "San pham null"; return false; }
    if (timTheoMa(sp->getMa())) {
        loi = "Trung ma san pham: " + sp->getMa();
        delete sp;
        return false;
    }
    dsSanPham.push_back(sp);
    return true;
}

SanPham* CuaHang::timTheoMa(const std::string& ma) const {
    for (SanPham* sp : dsSanPham) if (sp->getMa() == ma) return sp;
    return nullptr;
}

bool CuaHang::nhapHang(const std::string& ma, int soLuong, std::string& loi) {
    SanPham* sp = timTheoMa(ma);
    if (!sp) { loi = "Khong tim thay ma " + ma; return false; }
    if (!sp->nhapThem(soLuong)) { loi = "So luong nhap phai > 0"; return false; }
    return true;
}

std::vector<const SanPham*> CuaHang::timTheoTen(const std::string& tuKhoa) const {
    std::vector<const SanPham*> kq;
    std::string k = thuong(tuKhoa);
    for (const SanPham* sp : dsSanPham)
        if (thuong(sp->getTen()).find(k) != std::string::npos) kq.push_back(sp);
    return kq;
}

std::vector<const SanPham*> CuaHang::locTheoGia(double tu, double den) const {
    std::vector<const SanPham*> kq;
    for (const SanPham* sp : dsSanPham) {
        double g = sp->tinhDonGiaThucTe();
        if (g >= tu && g <= den) kq.push_back(sp);
    }
    return kq;
}

std::vector<const SanPham*> CuaHang::locTheoLoai(const std::string& loai) const {
    std::vector<const SanPham*> kq;
    std::string k = thuong(loai);
    for (const SanPham* sp : dsSanPham)
        if (thuong(sp->loaiSP()).find(k) != std::string::npos) kq.push_back(sp);
    return kq;
}

void CuaHang::sapXepTheoGia(bool tang) {
    std::sort(dsSanPham.begin(), dsSanPham.end(), [tang](const SanPham* a, const SanPham* b) {
        return tang ? a->tinhDonGiaThucTe() < b->tinhDonGiaThucTe()
                    : a->tinhDonGiaThucTe() > b->tinhDonGiaThucTe();
    });
}

HoaDon* CuaHang::timDon(const std::string& maHD) {
    for (auto& hd : dsHoaDon) if (hd.getMa() == maHD) return &hd;
    return nullptr;
}

const HoaDon* CuaHang::xemDon(const std::string& maHD) const {
    for (const auto& hd : dsHoaDon) if (hd.getMa() == maHD) return &hd;
    return nullptr;
}

std::string CuaHang::taoDonHang() {
    std::ostringstream os;
    os << "HD" << std::setw(3) << std::setfill('0') << ++demHD;
    dsHoaDon.push_back(HoaDon(os.str()));
    return os.str();
}

bool CuaHang::themVaoDon(const std::string& maHD, const std::string& maSP, int soLuong, std::string& loi) {
    HoaDon* hd = timDon(maHD);
    if (!hd) { loi = "Khong tim thay hoa don " + maHD; return false; }
    return hd->themDong(timTheoMa(maSP), soLuong, loi);
}

bool CuaHang::thanhToanDon(const std::string& maHD, std::string& loi) {
    HoaDon* hd = timDon(maHD);
    if (!hd) { loi = "Khong tim thay hoa don " + maHD; return false; }
    return hd->thanhToan(loi);
}

bool CuaHang::huyDon(const std::string& maHD, std::string& loi) {
    HoaDon* hd = timDon(maHD);
    if (!hd) { loi = "Khong tim thay hoa don " + maHD; return false; }
    return hd->huy(loi);
}

bool CuaHang::xuatHoaDon(const std::string& maHD, const std::string& tenFile, std::string& loi) const {
    const HoaDon* hd = xemDon(maHD);
    if (!hd) { loi = "Khong tim thay hoa don " + maHD; return false; }
    if (!hd->xuatFile(tenFile)) { loi = "Khong ghi duoc file " + tenFile; return false; }
    return true;
}

std::map<std::string, double> CuaHang::doanhThuTheoLoai() const {
    std::map<std::string, double> kq;
    for (const auto& hd : dsHoaDon) {
        if (hd.getTrangThai() != TrangThai::DaThanhToan) continue;
        for (const auto& d : hd.getDong()) kq[d.getLoai()] += d.thanhTien();
    }
    return kq;
}

double CuaHang::tongDoanhThu() const {
    double t = 0;
    for (const auto& hd : dsHoaDon)
        if (hd.getTrangThai() == TrangThai::DaThanhToan) t += hd.tongTien();
    return t;
}

void CuaHang::khoiTaoDuLieuMau() {
    std::string loi;
    themSanPham(new DoUong("DU01", "Nuoc suoi 500ml", 8000, 100, 500), loi);
    themSanPham(new DoUong("DU02", "Tra xanh 0 do", 12000, 60, 455), loi);
    themSanPham(new DoUong("DU03", "Ca phe lon", 15000, 40, 240), loi);
    themSanPham(new ThucPhamTuoi("TP01", "Thit heo 500g", 70000, 20, "20/12/2026", 3000), loi);
    themSanPham(new ThucPhamTuoi("TP02", "Rau muong bo", 10000, 30, "19/12/2026", 1000), loi);
    themSanPham(new ThucPhamTuoi("TP03", "Sua tuoi 1L", 32000, 25, "25/12/2026", 2000), loi);
    themSanPham(new DoGiaDung("GD01", "Noi com dien", 850000, 8, 24, 10), loi);
    themSanPham(new DoGiaDung("GD02", "Binh dun nuoc", 320000, 12, 12, 0), loi);
    themSanPham(new DoGiaDung("GD03", "Quat dung", 560000, 5, 12, 20), loi);
}
