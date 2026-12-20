#ifndef QUANLYLICH_H
#define QUANLYLICH_H

#include <vector>
#include <string>
using namespace std;

class PhongHoc;
class LopHocPhan;

const int MAX_PHONG = 50;

class QuanLyLich {
private:
    PhongHoc* dsPhong[MAX_PHONG];
    int soPhong;

    void inMotLop(const LopHocPhan* lop) const;
    PhongHoc* timPhong(const string& maPhong) const;

public:
    QuanLyLich();
    void themPhong(PhongHoc* p);
    void hienThiDanhSachPhong() const;

    void inLichTheoPhong(const vector<LopHocPhan*>& dsLop, const string& maPhong) const;
    void inLichTheoNgay(const vector<LopHocPhan*>& dsLop, const string& ngay) const;
    void inLopChuaXep(const vector<LopHocPhan*>& dsLop) const;

    void kiemTraTrungGiangVien(const vector<LopHocPhan*>& dsLop) const;
    void kiemTraTrungPhong(const vector<LopHocPhan*>& dsLop) const;
    void kiemTraVuotSucChua(const vector<LopHocPhan*>& dsLop) const;
    void kiemTraTatCaXungDot(const vector<LopHocPhan*>& dsLop) const;
};

#endif

