#include "QuanLyLich.h"
#include "PhongHoc.h"
#include "LopHocPhan.h"
#include <iostream>

QuanLyLich::QuanLyLich() : soPhong(0) {}

PhongHoc* QuanLyLich::timPhong(const string& maPhong) const {
    for (int i = 0; i < soPhong; i++) {
        if (dsPhong[i] && dsPhong[i]->getMaPhong() == maPhong) return dsPhong[i];
    }
    return NULL;
}

void QuanLyLich::themPhong(PhongHoc* p) {
    if (!p || soPhong >= MAX_PHONG) return;
    dsPhong[soPhong++] = p;
}

void QuanLyLich::hienThiDanhSachPhong() const {
    if (soPhong == 0) {
        cout << "Danh sach phong hoc dang rong!\n";
        return;
    }
    for (int i = 0; i < soPhong; i++) {
        cout << (i + 1) << ". " << dsPhong[i]->getMaPhong()
             << " | " << dsPhong[i]->loaiPhong()
             << " | Suc chua: " << dsPhong[i]->sucChua() << endl;
    }
}

void QuanLyLich::inMotLop(const LopHocPhan* lop) const {
    if (!lop) return;
    const TietHoc& t = lop->getTietHoc();
    cout << lop->getMaLop() << " | " << lop->getTenHocPhan()
         << " | " << t.getNgayHoc() << " (" << t.getTietBatDau() << "-" << t.getTietKetThuc() << ")"
         << " | GV: " << lop->getGiangVien().getHoTen()
         << " | Phong: " << (lop->getMaPhong().empty() ? "Chua xep" : lop->getMaPhong()) << endl;
}

void QuanLyLich::inLichTheoPhong(const vector<LopHocPhan*>& dsLop, const string& maPhong) const {
    bool co = false;
    for (int i = 0; i < (int)dsLop.size(); i++) {
        if (dsLop[i] && dsLop[i]->getMaPhong() == maPhong) {
            inMotLop(dsLop[i]);
            co = true;
        }
    }
    if (!co) cout << "Phong nay chua co lop nao!\n";
}

void QuanLyLich::inLichTheoNgay(const vector<LopHocPhan*>& dsLop, const string& ngay) const {
    bool co = false;
    for (int i = 0; i < (int)dsLop.size(); i++) {
        if (dsLop[i] && dsLop[i]->getTietHoc().getNgayHoc() == ngay) {
            inMotLop(dsLop[i]);
            co = true;
        }
    }
    if (!co) cout << "Khong co lop nao trong ngay nay!\n";
}

void QuanLyLich::inLopChuaXep(const vector<LopHocPhan*>& dsLop) const {
    bool co = false;
    for (int i = 0; i < (int)dsLop.size(); i++) {
        if (dsLop[i] && dsLop[i]->getMaPhong().empty()) {
            inMotLop(dsLop[i]);
            co = true;
        }
    }
    if (!co) cout << "Tat ca lop da duoc xep phong!\n";
}

void QuanLyLich::kiemTraTrungGiangVien(const vector<LopHocPhan*>& dsLop) const {
    bool loi = false;
    for (int i = 0; i < (int)dsLop.size(); i++) {
        for (int j = i + 1; j < (int)dsLop.size(); j++) {
            if (!dsLop[i] || !dsLop[j]) continue;
            if (dsLop[i]->getGiangVien().getMaGV() == dsLop[j]->getGiangVien().getMaGV() &&
                dsLop[i]->getTietHoc().trungTiet(dsLop[j]->getTietHoc())) {
                cout << "[TRUNG GV] " << dsLop[i]->getMaLop() << " va " << dsLop[j]->getMaLop() << endl;
                loi = true;
            }
        }
    }
    if (!loi) cout << "Khong trung lich giang vien.\n";
}

void QuanLyLich::kiemTraTrungPhong(const vector<LopHocPhan*>& dsLop) const {
    bool loi = false;
    for (int i = 0; i < (int)dsLop.size(); i++) {
        for (int j = i + 1; j < (int)dsLop.size(); j++) {
            if (!dsLop[i] || !dsLop[j]) continue;
            if (!dsLop[i]->getMaPhong().empty() &&
                dsLop[i]->getMaPhong() == dsLop[j]->getMaPhong() &&
                dsLop[i]->getTietHoc().trungTiet(dsLop[j]->getTietHoc())) {
                cout << "[TRUNG PHONG] " << dsLop[i]->getMaLop() << " va " << dsLop[j]->getMaLop() << endl;
                loi = true;
            }
        }
    }
    if (!loi) cout << "Khong trung phong hoc.\n";
}

void QuanLyLich::kiemTraVuotSucChua(const vector<LopHocPhan*>& dsLop) const {
    bool loi = false;
    for (int i = 0; i < (int)dsLop.size(); i++) {
        LopHocPhan* lop = dsLop[i];
        if (!lop || lop->getMaPhong().empty()) continue;
        PhongHoc* p = timPhong(lop->getMaPhong());
        if (p && lop->getSiSo() > p->sucChua()) {
            cout << "[VUOT SUC CHUA] " << lop->getMaLop()
                 << " (" << lop->getSiSo() << "/" << p->sucChua() << ")\n";
            loi = true;
        }
    }
    if (!loi) cout << "Khong co lop vuot suc chua.\n";
}

void QuanLyLich::kiemTraTatCaXungDot(const vector<LopHocPhan*>& dsLop) const {
    kiemTraTrungPhong(dsLop);
    kiemTraTrungGiangVien(dsLop);
    kiemTraVuotSucChua(dsLop);
}

