
#include <iostream>
#include "QuanLyLich.h"
#include "PhongHoc.h"

using namespace std;

// Ham khoi tao
QuanLyLich::QuanLyLich() {
}

// Them phong hoc
void QuanLyLich::themPhong(PhongHoc* p) {
    if (p == NULL) {
        cout << "Phong hoc khong hop le!\n";
        return;
    }

    dsPhong.push_back(p);
}

// Hien thi danh sach phong
void QuanLyLich::hienThiDanhSachPhong() const {
    if (dsPhong.empty()) {
        cout << "Danh sach phong hoc dang rong!\n";
        return;
    }

    for (int i = 0; i < dsPhong.size(); i++) {
        cout << "\nPhong hoc thu " << i + 1 << endl;
        cout << "Ma phong: " << dsPhong[i]->getMaPhong() << endl;
        cout << "Loai phong: " << dsPhong[i]->loaiPhong() << endl;
        cout << "Suc chua: " << dsPhong[i]->sucChua() << endl;
        cout << "----------------------\n";
    }
}

