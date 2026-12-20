#include "TietHoc.h"
#include <limits>

TietHoc::TietHoc(string ngay, int batDau, int ketThuc) {
    ngayHoc = ngay;
    tietBatDau = batDau;
    tietKetThuc = ketThuc;
}

int TietHoc::operator-(const TietHoc& other) const {
    if (ngayHoc != other.ngayHoc) return -999; // khac ngay
    return tietBatDau - other.tietBatDau;
}

string TietHoc::getNgayHoc() const { return ngayHoc; }
int TietHoc::getTietBatDau() const { return tietBatDau; }
int TietHoc::getTietKetThuc() const { return tietKetThuc; }

bool TietHoc::operator<(const TietHoc& other) const {
    if (ngayHoc != other.ngayHoc) return ngayHoc < other.ngayHoc;
    return tietBatDau < other.tietBatDau;
}

bool TietHoc::trungTiet(const TietHoc& other) const {
    if (ngayHoc != other.ngayHoc) return false;
    return !(tietKetThuc < other.tietBatDau || other.tietKetThuc < tietBatDau);
}

void TietHoc::nhap() {
    cout << "Nhap ngay hoc (VD: Thu 2): ";
    cin >> ws;
    getline(cin, ngayHoc);

    while (true) {
        cout << "Nhap tiet bat dau: ";
        if (!(cin >> tietBatDau)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nhap so nguyen!\n";
            continue;
        }
        cout << "Nhap tiet ket thuc: ";
        if (!(cin >> tietKetThuc)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nhap so nguyen!\n";
            continue;
        }
        if (tietBatDau < 1 || tietKetThuc < tietBatDau) {
            cout << "Tiet hoc khong hop le! Nhap lai.\n";
            continue;
        }
        break;
    }
}

void TietHoc::hienThi() const {
    cout << "Ngay hoc: " << ngayHoc
         << " | Tiet " << tietBatDau << "-" << tietKetThuc << endl;
}

