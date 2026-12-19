#include "LopHocPhan.h"

LopHocPhan::LopHocPhan(string ma, string ten, int siSo) {
    maLop = ma;
    tenHocPhan = ten;
    this->siSo = siSo;
}

LopHocPhan::~LopHocPhan() {}

string LopHocPhan::getMaLop() const {
    return maLop;
}

string LopHocPhan::getTenHocPhan() const {
    return tenHocPhan;
}

int LopHocPhan::getSiSo() const {
    return siSo;
}

string LopHocPhan::loaiLop() const {
    return "";
}

LopLyThuyet::LopLyThuyet(string ma, string ten, int siSo)
    : LopHocPhan(ma, ten, siSo) {}

LopThucHanh::LopThucHanh(string ma, string ten, int siSo)
    : LopHocPhan(ma, ten, siSo) {}
