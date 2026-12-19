
#ifndef LOPHOCPHAN_H
#define LOPHOCPHAN_H

#include <iostream>
#include <string>
#include <vector>
#include "GiangVien.h"
#include "TietHoc.h"

using namespace std;

class PhongHoc;

class LopHocPhan {
protected:
    string maLop;
    string tenHocPhan;
    int siSo;

    GiangVien giangVien;
    TietHoc tietHoc;
    string maPhong;

    // Ham kiem tra rieng cua tung loai lop
    virtual bool kiemTraDieuKienRieng(const PhongHoc& phong) const = 0;

public:
    LopHocPhan(string ma = "", string ten = "", int siSo = 0,
               GiangVien gv = GiangVien(),
               TietHoc tiet = TietHoc());

    virtual ~LopHocPhan();

    string getMaLop() const;
    string getTenHocPhan() const;
    int getSiSo() const;

    const GiangVien& getGiangVien() const;
    const TietHoc& getTietHoc() const;
    string getMaPhong() const;

    void setGiangVien(const GiangVien& gv);
    void setTietHoc(const TietHoc& tiet);
    void setMaPhong(string ma);

    virtual string loaiLop() const = 0;

    void hienThi() const;

    // Template Method
    bool kiemTraXep(const PhongHoc& phong) const;
};

class LopLyThuyet : public LopHocPhan {
public:
    LopLyThuyet(string ma = "", string ten = "", int siSo = 0,
                GiangVien gv = GiangVien(),
                TietHoc tiet = TietHoc());

    string loaiLop() const override;

protected:
    bool kiemTraDieuKienRieng(const PhongHoc& phong) const override;
};

class LopThucHanh : public LopHocPhan {
public:
    LopThucHanh(string ma = "", string ten = "", int siSo = 0,
                GiangVien gv = GiangVien(),
                TietHoc tiet = TietHoc());

    string loaiLop() const override;

protected:
    bool kiemTraDieuKienRieng(const PhongHoc& phong) const override;
};

// In thoi khoa bieu theo giang vien
void inThoiKhoaBieuTheoGiangVien(
    const vector<LopHocPhan*>& dsLop,
    const string& maGV
);

// Tao du lieu lop hoc phan mau
void taoDuLieuLopHocPhanMau(
    const vector<GiangVien>& dsGV,
    vector<LopHocPhan*>& dsLop
);

#endif

