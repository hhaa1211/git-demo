#ifndef XEPLICH_H
#define XEPLICH_H

#include <vector>
using namespace std;

class LopHocPhan;
class PhongHoc;

const int MAX_LOP = 100;

// Lop truu tuong dinh nghia chien luoc xep lich (mau Strategy)
class XepLich {
protected:
    int soLop;

    void xoaLichCu(const vector<LopHocPhan*>& dsLop);
    bool trungPhongKhiXep(const LopHocPhan* lop, const PhongHoc* phong, const vector<LopHocPhan*>& dsLop) const;
    bool trungGiangVienKhiXep(const LopHocPhan* lop, const vector<LopHocPhan*>& dsLop) const;
    bool xepMotLop(LopHocPhan* lop, const vector<LopHocPhan*>& dsLop, const vector<PhongHoc*>& dsPhong, bool chonPhongNhoNhat);

public:
    XepLich() : soLop(0) {}
    virtual ~XepLich() {}

    virtual int xepLich(const vector<LopHocPhan*>& dsLop, const vector<PhongHoc*>& dsPhong) = 0;
};

// Chien luoc 1: Uu tien phong phu hop nhat (du cho va suc chua nho nhat)
class XepTheoPhongPhuHop : public XepLich {
public:
    int xepLich(const vector<LopHocPhan*>& dsLop, const vector<PhongHoc*>& dsPhong) override;
};

// Chien luoc 2: Uu tien lich giang vien (sap xep theo GV roi xep lien tiep)
class XepTheoGiangVien : public XepLich {
public:
    int xepLich(const vector<LopHocPhan*>& dsLop, const vector<PhongHoc*>& dsPhong) override;
};

#endif
