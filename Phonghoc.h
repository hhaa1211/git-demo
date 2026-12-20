#ifndef PHONGHOC_H
#define PHONGHOC_H

#include <string>
using namespace std;

class LopHocPhan;

class PhongHoc {
protected:
    string maPhong;
    int sucChuaToiDa;

public:
    PhongHoc(string ma = "", int sc = 0);
    virtual ~PhongHoc() {}

    string getMaPhong() const;
    virtual int sucChua() const;
    virtual bool phuHopVoi(const LopHocPhan& lop) const = 0;
    virtual string loaiPhong() const = 0;
};

class PhongLyThuyet : public PhongHoc {
public:
    PhongLyThuyet(string ma = "", int sc = 0);
    bool phuHopVoi(const LopHocPhan& lop) const override;
    string loaiPhong() const override;
};

class PhongMay : public PhongLyThuyet {
public:
    PhongMay(string ma = "", int sc = 0);
    bool phuHopVoi(const LopHocPhan& lop) const override;
    string loaiPhong() const override;
};

class PhongMayChuyenDung : public PhongMay {
public:
    PhongMayChuyenDung(string ma = "", int sc = 0);
    bool phuHopVoi(const LopHocPhan& lop) const override;
    string loaiPhong() const override;
};

class PhongThiNghiem : public PhongHoc {
public:
    PhongThiNghiem(string ma = "", int sc = 0);
    bool phuHopVoi(const LopHocPhan& lop) const override;
    string loaiPhong() const override;
};

#endif

