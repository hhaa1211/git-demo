#ifndef LOPHOCPHAN_H
#define LOPHOCPHAN_H

#include <iostream>
#include <string>
using namespace std;

class LopHocPhan {
protected:
    string maLop;
    string tenHocPhan;
    int siSo;

public:
    LopHocPhan(string ma = "", string ten = "", int siSo = 0);
    virtual ~LopHocPhan();

    string getMaLop() const;
    string getTenHocPhan() const;
    int getSiSo() const;

    virtual string loaiLop() const;
};

class LopLyThuyet : public LopHocPhan {
public:
    LopLyThuyet(string ma = "", string ten = "", int siSo = 0);
};

class LopThucHanh : public LopHocPhan {
public:
    LopThucHanh(string ma = "", string ten = "", int siSo = 0);
};

#endif
