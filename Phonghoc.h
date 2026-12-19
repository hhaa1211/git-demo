
#ifndef PHONGHOC_H
#define PHONGHOC_H

#include <string>
using namespace std;

class LopHocPhan;

// LOP CO SO
class PhongHoc {
protected:
    string maPhong;
    int sucChuaToiDa;

public:
    PhongHoc(string ma = "", int sucChua = 0);
    virtual ~PhongHoc();

    string getMaPhong() const;

    // Ham ao
    virtual int sucChua() const;

    // Kiem tra phong co phu hop voi lop hoc phan
    virtual bool phuHopVoi(const LopHocPhan& lop) const = 0;

    virtual string loaiPhong() const = 0;
};

// PHONG LY THUYET
class PhongLyThuyet : public PhongHoc {
public:
    PhongLyThuyet(string ma = "", int sucChua = 0);

    int sucChua() const override;
    bool phuHopVoi(const LopHocPhan& lop) const override;
    string loaiPhong() const override;
};

// PHONG MAY
class PhongMay : public PhongLyThuyet {
public:
    PhongMay(string ma = "", int sucChua = 0);

    int sucChua() const override;
    bool phuHopVoi(const LopHocPhan& lop) const override;
    string loaiPhong() const override;
};

// PHONG MAY CHUYEN DUNG
class PhongMayChuyenDung : public PhongMay {
public:
    PhongMayChuyenDung(string ma = "", int sucChua = 0);

    int sucChua() const override;
    bool phuHopVoi(const LopHocPhan& lop) const override;
    string loaiPhong() const override;
};

// PHONG THI NGHIEM
class PhongThiNghiem : public PhongHoc {
public:
    PhongThiNghiem(string ma = "", int sucChua = 0);

    int sucChua() const override;
    bool phuHopVoi(const LopHocPhan& lop) const override;
    string loaiPhong() const override;
};

#endif

