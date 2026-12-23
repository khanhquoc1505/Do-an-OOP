#pragma once
#include <string>

// Lop co so TRUU TUONG: moi san pham deu "la mot" SanPham (is-a).
class SanPham {
private:
    std::string maSP;
    std::string ten;
    double giaBan;   // > 0
    int tonKho;      // >= 0

public:
    // Nem std::invalid_argument neu du lieu sai (YC1: khong de doi tuong sai ton tai)
    SanPham(const std::string& maMoi, const std::string& tenMoi, double giaMoi, int tonMoi);
    virtual ~SanPham() = default;   // BAT BUOC virtual destructor

    // Getter (const)
    const std::string& getMa() const { return maSP; }
    const std::string& getTen() const { return ten; }
    double getGiaBan() const { return giaBan; }
    int getTonKho() const { return tonKho; }

    // Thao tac cap nhat co kiem tra: sai thi tu choi (tra ve false), khong gan bua
    bool capNhatGia(double giaMoi);
    bool nhapThem(int soLuong);   // soLuong > 0
    bool giamTon(int soLuong);    // 0 < soLuong <= tonKho

    // ===== DA HINH =====
    // Don gia thuc te cua 1 don vi sau thue / phi bao quan / khuyen mai
    virtual double tinhDonGiaThucTe() const = 0;
    virtual std::string loaiSP() const = 0;
    virtual std::string thongTinThem() const = 0;

    virtual void hienThi() const;
    static void inTieuDe();
};
