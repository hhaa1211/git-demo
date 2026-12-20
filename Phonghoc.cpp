#include "PhongHoc.h"
#include "LopHocPhan.h"

PhongHoc::PhongHoc(string ma, int sc) : maPhong(ma), sucChuaToiDa(sc) {}
string PhongHoc::getMaPhong() const { return maPhong; }
int PhongHoc::sucChua() const { return sucChuaToiDa; }

PhongLyThuyet::PhongLyThuyet(string ma, int sc) : PhongHoc(ma, sc) {}
bool PhongLyThuyet::phuHopVoi(const LopHocPhan& lop) const {
    return lop.loaiLop() == "Ly thuyet";
}
string PhongLyThuyet::loaiPhong() const { return "Phong ly thuyet"; }

PhongMay::PhongMay(string ma, int sc) : PhongLyThuyet(ma, sc) {}
bool PhongMay::phuHopVoi(const LopHocPhan& lop) const {
    return lop.loaiLop() == "Thuc hanh";
}
string PhongMay::loaiPhong() const { return "Phong may"; }

PhongMayChuyenDung::PhongMayChuyenDung(string ma, int sc) : PhongMay(ma, sc) {}
bool PhongMayChuyenDung::phuHopVoi(const LopHocPhan& lop) const {
    return lop.loaiLop() == "Thuc hanh";
}
string PhongMayChuyenDung::loaiPhong() const { return "Phong may chuyen dung"; }

PhongThiNghiem::PhongThiNghiem(string ma, int sc) : PhongHoc(ma, sc) {}
bool PhongThiNghiem::phuHopVoi(const LopHocPhan& lop) const {
    return lop.loaiLop() == "Thuc hanh";
}
string PhongThiNghiem::loaiPhong() const { return "Phong thi nghiem"; }

