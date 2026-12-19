
#include "PhongHoc.h"
#include "LopHocPhan.h"

// ================= PHONG HOC =================

PhongHoc::PhongHoc(string ma, int sc) {
    maPhong = ma;
    sucChuaToiDa = sc;
}

PhongHoc::~PhongHoc() {}

string PhongHoc::getMaPhong() const {
    return maPhong;
}

int PhongHoc::sucChua() const {
    return sucChuaToiDa;
}

// ================= PHONG LY THUYET =================

PhongLyThuyet::PhongLyThuyet(string ma, int sc)
    : PhongHoc(ma, sc) {}

int PhongLyThuyet::sucChua() const {
    return sucChuaToiDa;
}

bool PhongLyThuyet::phuHopVoi(
    const LopHocPhan& lop
) const {
    return lop.loaiLop() == "Ly thuyet"
        && sucChuaToiDa >= lop.getSiSo();
}

string PhongLyThuyet::loaiPhong() const {
    return "Phong ly thuyet";
}

// ================= PHONG MAY =================

PhongMay::PhongMay(string ma, int sc)
    : PhongLyThuyet(ma, sc) {}

int PhongMay::sucChua() const {
    return sucChuaToiDa;
}

bool PhongMay::phuHopVoi(
    const LopHocPhan& lop
) const {
    return lop.loaiLop() == "Thuc hanh"
        && sucChuaToiDa >= lop.getSiSo();
}

string PhongMay::loaiPhong() const {
    return "Phong may";
}

// ================= PHONG MAY CHUYEN DUNG =================

PhongMayChuyenDung::PhongMayChuyenDung(
    string ma, int sc
) : PhongMay(ma, sc) {}

int PhongMayChuyenDung::sucChua() const {
    return sucChuaToiDa;
}

bool PhongMayChuyenDung::phuHopVoi(
    const LopHocPhan& lop
) const {
    return lop.loaiLop() == "Thuc hanh"
        && sucChuaToiDa >= lop.getSiSo();
}

string PhongMayChuyenDung::loaiPhong() const {
    return "Phong may chuyen dung";
}

// ================= PHONG THI NGHIEM =================

PhongThiNghiem::PhongThiNghiem(
    string ma, int sc
) : PhongHoc(ma, sc) {}

int PhongThiNghiem::sucChua() const {
    return sucChuaToiDa;
}

bool PhongThiNghiem::phuHopVoi(
    const LopHocPhan& lop
) const {
    return lop.loaiLop() == "Thuc hanh"
        && sucChuaToiDa >= lop.getSiSo();
}

string PhongThiNghiem::loaiPhong() const {
    return "Phong thi nghiem";
}

