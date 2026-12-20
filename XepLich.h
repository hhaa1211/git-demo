#ifndef XEPLICH_H
#define XEPLICH_H

#include <vector>
using namespace std;

class LopHocPhan;
class PhongHoc;

const int MAX_LOP = 100;

// LOP CO SO: dinh nghia giao dien chung cho cac chien luoc xep lich
class XepLich {
protected:
    bool xungDot[MAX_LOP][MAX_LOP];
    int mau[MAX_LOP];
    int soLop;

    void taoDoThi(const vector<LopHocPhan*>& dsLop);
    bool phongDungDuoc(int i, int p) const;

    // Ham dung chung de thuc hien viec xep lich
    int xepTheoThuTu(const vector<LopHocPhan*>& dsLop,
                     const vector<PhongHoc*>& dsPhong,
                     const vector<int>& thuTu,
                     bool uuTienPhongPhuHop);

public:
    XepLich();
    virtual ~XepLich() {}

    // Ham ao thuan tuy: moi chien luoc se co cach xep rieng
    virtual int xepLich(const vector<LopHocPhan*>& dsLop,
                        const vector<PhongHoc*>& dsPhong) = 0;
};

// CHIEN LUOC 1: Uu tien phong phu hop
class XepTheoPhongPhuHop : public XepLich {
public:
    int xepLich(const vector<LopHocPhan*>& dsLop,
                const vector<PhongHoc*>& dsPhong) override;
};

// CHIEN LUOC 2: Uu tien lich giang vien
class XepTheoGiangVien : public XepLich {
public:
    int xepLich(const vector<LopHocPhan*>& dsLop,
                const vector<PhongHoc*>& dsPhong) override;
};

#endif
