// main.cpp: CHI lo menu va nhap/xuat. Moi quy tac nghiep vu nam trong cac lop.
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include "CuaHang.h"
#include "DoUong.h"
#include "ThucPhamTuoi.h"
#include "DoGiaDung.h"

using namespace std;

// ---------- Ham nhap lieu ----------
string docDong(const string& nhac) {
    cout << nhac;
    string s;
    if (!getline(cin, s)) throw runtime_error("EOF");
    return s;
}
bool docInt(const string& nhac, int& out) {
    string s = docDong(nhac);
    try { size_t p; int v = stoi(s, &p); if (p != s.size()) return false; out = v; return true; }
    catch (...) { return false; }
}
bool docDouble(const string& nhac, double& out) {
    string s = docDong(nhac);
    try { size_t p; double v = stod(s, &p); if (p != s.size()) return false; out = v; return true; }
    catch (...) { return false; }
}
void baoLoiNhap() { cout << "  [LOI] Dinh dang nhap khong hop le.\n"; }

void inDanhSach(const vector<const SanPham*>& ds) {
    if (ds.empty()) { cout << "  (khong co ket qua)\n"; return; }
    SanPham::inTieuDe();
    for (const SanPham* sp : ds) sp->hienThi();   // goi ham ao
}

// ---------- Cac chuc nang menu ----------
void hienThiTatCa(const CuaHang& ch) {
    SanPham::inTieuDe();
    for (const SanPham* sp : ch.getDanhSach()) sp->hienThi();
}

void themDoUong(CuaHang& ch) {
    string ma = docDong("Ma: "), ten = docDong("Ten: ");
    double gia; int ton, dt;
    if (!docDouble("Gia ban: ", gia) || !docInt("Ton kho: ", ton) || !docInt("Dung tich (ml): ", dt)) return baoLoiNhap();
    try {
        string loi;
        if (ch.themSanPham(new DoUong(ma, ten, gia, ton, dt), loi)) cout << "  Da them.\n";
        else cout << "  [TU CHOI] " << loi << "\n";
    } catch (const exception& e) { cout << "  [TU CHOI] " << e.what() << "\n"; }
}

void themThucPham(CuaHang& ch) {
    string ma = docDong("Ma: "), ten = docDong("Ten: ");
    double gia, phi; int ton;
    if (!docDouble("Gia ban: ", gia) || !docInt("Ton kho: ", ton)) return baoLoiNhap();
    string hd = docDong("Han dung: ");
    if (!docDouble("Phi bao quan/sp: ", phi)) return baoLoiNhap();
    try {
        string loi;
        if (ch.themSanPham(new ThucPhamTuoi(ma, ten, gia, ton, hd, phi), loi)) cout << "  Da them.\n";
        else cout << "  [TU CHOI] " << loi << "\n";
    } catch (const exception& e) { cout << "  [TU CHOI] " << e.what() << "\n"; }
}

void themGiaDung(CuaHang& ch) {
    string ma = docDong("Ma: "), ten = docDong("Ten: ");
    double gia, km; int ton, bh;
    if (!docDouble("Gia ban: ", gia) || !docInt("Ton kho: ", ton) ||
        !docInt("Bao hanh (thang): ", bh) || !docDouble("Khuyen mai (%): ", km)) return baoLoiNhap();
    try {
        string loi;
        if (ch.themSanPham(new DoGiaDung(ma, ten, gia, ton, bh, km), loi)) cout << "  Da them.\n";
        else cout << "  [TU CHOI] " << loi << "\n";
    } catch (const exception& e) { cout << "  [TU CHOI] " << e.what() << "\n"; }
}

void nhapHang(CuaHang& ch) {
    string ma = docDong("Ma san pham: "); int sl;
    if (!docInt("So luong nhap: ", sl)) return baoLoiNhap();
    string loi;
    cout << (ch.nhapHang(ma, sl, loi) ? "  Da nhap hang.\n" : "  [TU CHOI] " + loi + "\n");
}

void timKiem(const CuaHang& ch) {
    int c;
    if (!docInt("1. Theo ma  2. Theo ten  3. Theo loai: ", c)) return baoLoiNhap();
    if (c == 1) {
        const SanPham* sp = ch.timTheoMa(docDong("Ma: "));
        if (sp) { SanPham::inTieuDe(); sp->hienThi(); } else cout << "  (khong thay)\n";
    } else if (c == 2) inDanhSach(ch.timTheoTen(docDong("Tu khoa: ")));
    else if (c == 3) inDanhSach(ch.locTheoLoai(docDong("Loai (vd: uong, tuoi, gia dung): ")));
    else baoLoiNhap();
}

void locGia(const CuaHang& ch) {
    double tu, den;
    if (!docDouble("Gia thuc te tu: ", tu) || !docDouble("den: ", den)) return baoLoiNhap();
    inDanhSach(ch.locTheoGia(tu, den));
}

void sapXep(CuaHang& ch) {
    int c;
    if (!docInt("1. Gia tang  2. Gia giam: ", c) || (c != 1 && c != 2)) return baoLoiNhap();
    ch.sapXepTheoGia(c == 1);
    hienThiTatCa(ch);
}

void taoDon(CuaHang& ch) { cout << "  Da tao don: " << ch.taoDonHang() << "\n"; }

void themVaoDon(CuaHang& ch) {
    string hd = docDong("Ma hoa don: "), sp = docDong("Ma san pham: "); int sl;
    if (!docInt("So luong: ", sl)) return baoLoiNhap();
    string loi;
    cout << (ch.themVaoDon(hd, sp, sl, loi) ? "  Da them vao don.\n" : "  [TU CHOI] " + loi + "\n");
}

void thanhToan(CuaHang& ch) {
    string hd = docDong("Ma hoa don: "), loi;
    if (ch.thanhToanDon(hd, loi)) { cout << "  Thanh toan thanh cong.\n"; ch.xemDon(hd)->hienThi(); }
    else cout << "  [TU CHOI] " << loi << "\n";
}

void huyDon(CuaHang& ch) {
    string hd = docDong("Ma hoa don: "), loi;
    cout << (ch.huyDon(hd, loi) ? "  Da huy, ton kho da hoan lai.\n" : "  [TU CHOI] " + loi + "\n");
}

void xemDon(const CuaHang& ch) {
    if (ch.getDanhSachDon().empty()) { cout << "  (chua co don nao)\n"; return; }
    for (const auto& hd : ch.getDanhSachDon()) { hd.hienThi(); cout << "\n"; }
}

void thongKe(const CuaHang& ch) {
    auto m = ch.doanhThuTheoLoai();
    cout << fixed << setprecision(0);
    if (m.empty()) cout << "  (chua co doanh thu)\n";
    for (const auto& kv : m) cout << "  " << left << setw(16) << kv.first << right << setw(12) << kv.second << "\n";
    cout << "  TONG DOANH THU: " << ch.tongDoanhThu() << "\n";
}

void xuatFile(const CuaHang& ch) {
    string hd = docDong("Ma hoa don: "), f = docDong("Ten file (vd: hd.txt): "), loi;
    cout << (ch.xuatHoaDon(hd, f, loi) ? "  Da xuat file.\n" : "  [TU CHOI] " + loi + "\n");
}

void inMenu() {
    cout << "\n===== CUA HANG & DON HANG =====\n"
         << " 1. Hien thi san pham        9. Tao don hang\n"
         << " 2. Them do uong            10. Them san pham vao don\n"
         << " 3. Them thuc pham tuoi     11. Thanh toan don\n"
         << " 4. Them do gia dung        12. Huy don\n"
         << " 5. Nhap them hang          13. Xem cac don\n"
         << " 6. Tim kiem                14. Thong ke doanh thu theo loai\n"
         << " 7. Loc theo khoang gia     15. Xuat hoa don ra file\n"
         << " 8. Sap xep theo gia         0. Thoat\n";
}

int main() {
    CuaHang ch;
    ch.khoiTaoDuLieuMau();
    try {
        while (true) {
            inMenu();
            int c;
            if (!docInt("Chon: ", c)) { baoLoiNhap(); continue; }
            if (c == 0) break;
            switch (c) {
                case 1: hienThiTatCa(ch); break;
                case 2: themDoUong(ch); break;
                case 3: themThucPham(ch); break;
                case 4: themGiaDung(ch); break;
                case 5: nhapHang(ch); break;
                case 6: timKiem(ch); break;
                case 7: locGia(ch); break;
                case 8: sapXep(ch); break;
                case 9: taoDon(ch); break;
                case 10: themVaoDon(ch); break;
                case 11: thanhToan(ch); break;
                case 12: huyDon(ch); break;
                case 13: xemDon(ch); break;
                case 14: thongKe(ch); break;
                case 15: xuatFile(ch); break;
                default: cout << "  Lua chon khong ton tai.\n";
            }
        }
    } catch (const runtime_error&) { cout << "\n"; }
    cout << "Tam biet!\n";
    return 0;
}
