
#ifndef QUANLYLICH_H
#define QUANLYLICH_H

#include <vector>
#include <string>
using namespace std;

class PhongHoc;

class QuanLyLich {
private:
    vector<PhongHoc*> dsPhong;

public:
    QuanLyLich();

    void themPhong(PhongHoc* p);

    void hienThiDanhSachPhong() const;
};

#endif

