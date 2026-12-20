
#include <iostream>
#include "XepLich.h"
#include "LopHocPhan.h"
#include "PhongHoc.h"

using namespace std;

// Ham khoi tao
XepLich::XepLich() {
    soLop = 0;
}

// Tao do thi xung dot
void XepLich::taoDoThi(const vector<LopHocPhan*>& dsLop) {
    for (int i = 0; i < soLop; i++) {
        for (int j = 0; j < soLop; j++) {
            if (i == j) {
                xungDot[i][j] = false;
            }
            else {
                xungDot[i][j] =
                    dsLop[i]->getTietHoc().trungTiet(
                        dsLop[j]->getTietHoc()
                    );
            }
        }
    }
}

// Kiem tra lop i co the dung phong p khong
bool XepLich::phongDungDuoc(int i, int p) const {
    for (int j = 0; j < soLop; j++) {
        if (xungDot[i][j] && mau[j] == p) {
            return false;
        }
    }
    return true;
}

// CHIEN LUOC 1: Uu tien phong phu hop
int XepTheoPhongPhuHop::xepLich(
    const vector<LopHocPhan*>& dsLop,
    const vector<PhongHoc*>& dsPhong) {

    soLop = dsLop.size();

    if (soLop > MAX_LOP) {
        cout << "Qua nhieu lop, chi xep "
             << MAX_LOP << " lop dau tien!\n";
        soLop = MAX_LOP;
    }

    for (int i = 0; i < soLop; i++) {
        mau[i] = -1;
        dsLop[i]->setMaPhong("");
    }

    taoDoThi(dsLop);

    int soLopDaXep = 0;

    for (int i = 0; i < soLop; i++) {
        for (int p = 0; p < dsPhong.size(); p++) {

            if (dsPhong[p] == NULL) {
                continue;
            }

            if (!dsLop[i]->kiemTraXep(*dsPhong[p])) {
                continue;
            }

            if (!phongDungDuoc(i, p)) {
                continue;
            }

            mau[i] = p;
            dsLop[i]->setMaPhong(dsPhong[p]->getMaPhong());
            soLopDaXep++;
            break;
        }
    }

    return soLopDaXep;
}

// CHIEN LUOC 2: Uu tien lich giang vien
int XepTheoGiangVien::xepLich(
    const vector<LopHocPhan*>& dsLop,
    const vector<PhongHoc*>& dsPhong) {

    soLop = dsLop.size();

    if (soLop > MAX_LOP) {
        cout << "Qua nhieu lop, chi xep "
             << MAX_LOP << " lop dau tien!\n";
        soLop = MAX_LOP;
    }

    for (int i = 0; i < soLop; i++) {
        mau[i] = -1;
        dsLop[i]->setMaPhong("");
    }

    taoDoThi(dsLop);

    int thuTu[MAX_LOP];

    // Tao thu tu uu tien: lop co nhieu xung dot hon xep truoc
    for (int i = 0; i < soLop; i++) {
        thuTu[i] = i;
    }

    for (int i = 0; i < soLop - 1; i++) {
        for (int j = i + 1; j < soLop; j++) {

            int demI = 0;
            int demJ = 0;

            for (int k = 0; k < soLop; k++) {
                if (xungDot[thuTu[i]][k]) {
                    demI++;
                }

                if (xungDot[thuTu[j]][k]) {
                    demJ++;
                }
            }

            if (demJ > demI) {
                int tam = thuTu[i];
                thuTu[i] = thuTu[j];
                thuTu[j] = tam;
            }
        }
    }

    int soLopDaXep = 0;

    // Xep theo thu tu uu tien
    for (int i = 0; i < soLop; i++) {
        int viTriLop = thuTu[i];

        for (int p = 0; p < dsPhong.size(); p++) {

            if (dsPhong[p] == NULL) {
                continue;
            }

            if (!dsLop[viTriLop]->kiemTraXep(*dsPhong[p])) {
                continue;
            }

            if (!phongDungDuoc(viTriLop, p)) {
                continue;
            }

            mau[viTriLop] = p;
            dsLop[viTriLop]->setMaPhong(
                dsPhong[p]->getMaPhong()
            );

            soLopDaXep++;
            break;
        }
    }

    return soLopDaXep;
}

