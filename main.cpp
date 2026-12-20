#include <iostream>
#include <limits>
#include "PhongHoc.h"
#include "QuanLyLich.h"
#include <string>
#include "TietHoc.h"
#include "GiangVien.h"
#include "LopHocPhan.h"
#include "XepLich.h"
#include<vector>
using namespace std;
vector<GiangVien> danhSachGV;
vector<TietHoc> danhSachTietHoc;
QuanLyLich quanLy;
vector<PhongHoc*> cacPhongDaCapPhat;
vector<LopHocPhan*> danhSachLopHocPhan;
XepLich boXepLich;
using namespace std;
// Them giang vien
void themGiangVien() {
    string ma, ten;

   	cout << "Nhap ma giang vien: ";
	cin >> ma;

	cout << "Nhap ho ten giang vien: ";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	getline(cin, ten);

    GiangVien gv(ma, ten);
    danhSachGV.push_back(gv);

    cout << "Them giang vien thanh cong!" << endl;
}

// Hien thi danh sach giang vien
void hienThiDanhSachGV() {
    if (danhSachGV.empty()) {
        cout << "Danh sach giang vien dang rong!" << endl;
        return;
    }

    cout << "\n===== DANH SACH GIANG VIEN =====" << endl;

    for (int i = 0; i < danhSachGV.size(); i++) {
        cout << "\nGiang vien thu " << i + 1 << ":" << endl;
        danhSachGV[i].hienThi();
    }
}

// Tim giang vien theo ma
void timGiangVien() {
    string ma;
    cout << "Nhap ma giang vien can tim: ";
    cin >> ws;
    getline(cin, ma);

    for (int i = 0; i < danhSachGV.size(); i++) {
        if (danhSachGV[i].getMaGV() == ma) {
            cout << "Tim thay giang vien:" << endl;
            danhSachGV[i].hienThi();
            return;
        }
    }

    cout << "Khong tim thay giang vien!" << endl;
}
void xoaGiangVien() {
    string ma;

    cout << "Nhap ma giang vien can xoa: ";
    cin >> ws;
    getline(cin, ma);

    for (int i = 0; i < danhSachGV.size(); i++) {
        if (danhSachGV[i].getMaGV() == ma) {
            danhSachGV.erase(danhSachGV.begin() + i);
            cout << "Xoa giang vien thanh cong!" << endl;
            return;
        }
    }

    cout << "Khong tim thay giang vien!" << endl;
}

void themLopHocPhan() {
    if (danhSachGV.empty()) {
        cout << "Can them giang vien truoc!\n";
        return;
    }

    if (danhSachTietHoc.empty()) {
        cout << "Can them tiet hoc truoc!\n";
        return;
    }

    string ma, ten;
    int siSo, loai, chonGV, chonTiet;

    cout << "\n===== THEM LOP HOC PHAN =====\n";

    cout << "Nhap ma lop: ";
    cin >> ws;
    getline(cin, ma);

    cout << "Nhap ten hoc phan: ";
    getline(cin, ten);

    cout << "Nhap si so: ";
    cin >> siSo;

    if (siSo <= 0) {
        cout << "Si so khong hop le!\n";
        return;
    }

    cout << "\n1. Lop ly thuyet";
    cout << "\n2. Lop thuc hanh";
    cout << "\nChon loai lop: ";
    cin >> loai;

    if (loai != 1 && loai != 2) {
        cout << "Loai lop khong hop le!\n";
        return;
    }

    // Chon giang vien
    cout << "\n===== DANH SACH GIANG VIEN =====\n";

    for (int i = 0; i < danhSachGV.size(); i++) {
        cout << i + 1 << ". "
             << danhSachGV[i].getMaGV() << " - "
             << danhSachGV[i].getHoTen() << endl;
    }

    cout << "Chon giang vien: ";
    cin >> chonGV;

    if (chonGV < 1 || chonGV > danhSachGV.size()) {
        cout << "Giang vien khong hop le!\n";
        return;
    }

    // Chon tiet hoc
    cout << "\n===== DANH SACH TIET HOC =====\n";

    for (int i = 0; i < danhSachTietHoc.size(); i++) {
        cout << "\nTiet hoc thu " << i + 1 << ":\n";
        danhSachTietHoc[i].hienThi();
    }

    cout << "Chon tiet hoc: ";
    cin >> chonTiet;

    if (chonTiet < 1 || chonTiet > danhSachTietHoc.size()) {
        cout << "Tiet hoc khong hop le!\n";
        return;
    }

    GiangVien gv = danhSachGV[chonGV - 1];
    TietHoc tiet = danhSachTietHoc[chonTiet - 1];

    LopHocPhan* lop = NULL;

    if (loai == 1) {
        lop = new LopLyThuyet(ma, ten, siSo, gv, tiet);
    }
    else {
        lop = new LopThucHanh(ma, ten, siSo, gv, tiet);
    }

    danhSachLopHocPhan.push_back(lop);

    cout << "Them lop hoc phan thanh cong!\n";
}

void hienThiDanhSachLopHocPhan() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Danh sach lop hoc phan dang rong!\n";
        return;
    }

    cout << "\n===== DANH SACH LOP HOC PHAN =====\n";

    for (int i = 0; i < danhSachLopHocPhan.size(); i++) {
        cout << "\nLop hoc phan thu " << i + 1 << ":\n";

        danhSachLopHocPhan[i]->hienThi();

        cout << "-----------------------------\n";
    }
}
void kiemTraPhongPhuHop() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Chua co lop hoc phan!\n";
        return;
    }

    if (cacPhongDaCapPhat.empty()) {
        cout << "Chua co phong hoc!\n";
        return;
    }

    hienThiDanhSachLopHocPhan();

    int chon;
    cout << "Nhap so thu tu lop hoc phan can kiem tra: ";
    cin >> chon;

    if (chon < 1 || chon > danhSachLopHocPhan.size()) {
        cout << "Lua chon khong hop le!\n";
        return;
    }

    LopHocPhan* lop = danhSachLopHocPhan[chon - 1];
    bool timThay = false;

    cout << "\nCac phong phu hop:\n";

    for (int i = 0; i < cacPhongDaCapPhat.size(); i++) {
        PhongHoc* phong = cacPhongDaCapPhat[i];

        if (lop->kiemTraXep(*phong)) {
            cout << "Ma phong: " << phong->getMaPhong()
                 << " | Loai phong: " << phong->loaiPhong()
                 << " | Suc chua: " << phong->sucChua() << endl;

            timThay = true;
        }
    }

    if (!timThay) {
        cout << "Khong co phong nao phu hop!\n";
    }
}
void hienThiThoiKhoaBieuTheoGiangVien() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Chua co lop hoc phan!\n";
        return;
    }

    string maGV;
    cout << "Nhap ma giang vien: ";
    cin >> maGV;

    inThoiKhoaBieuTheoGiangVien(danhSachLopHocPhan, maGV);
}
void hienThiThoiKhoaBieuTheoPhong() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Chua co lop hoc phan!\n";
        return;
    }

    string maPhong;

    cout << "Nhap ma phong can xem: ";
    cin >> ws;
    getline(cin, maPhong);

    quanLy.inLichTheoPhong(danhSachLopHocPhan, maPhong);
}
void menuThoiKhoaBieu() {
    int chon;

    do {
        cout << "\n===== HIEN THI THOI KHOA BIEU =====\n";
        cout << "1. Xem theo giang vien\n";
        cout << "2. Xem theo phong hoc\n";
        cout << "3. Kiem tra trung lich giang vien\n";
        cout << "0. Quay lai\n";
        cout << "Nhap lua chon: ";
        cin >> chon;

        switch (chon) {
            case 1:
                hienThiThoiKhoaBieuTheoGiangVien();
                break;

            case 2:
                hienThiThoiKhoaBieuTheoPhong();
                break;
            case 3:
    			quanLy.kiemTraTrungGiangVien(danhSachLopHocPhan);
    			break;

            case 0:
                break;

            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}
void taoLopHocPhanMau() {
    if (!danhSachLopHocPhan.empty()) {
        cout << "Danh sach lop hoc phan da co du lieu!\n";
        return;
    }

    taoDuLieuLopHocPhanMau(danhSachGV, danhSachLopHocPhan);

    cout << "Da tao du lieu lop hoc phan mau!\n";
}
void menuLopHocPhan() {
    int chon;

    do {
        cout << "\n===== QUAN LY LOP HOC PHAN =====\n";
        cout << "1. Them lop hoc phan\n";
        cout << "2. Hien thi danh sach lop hoc phan\n";
        cout << "3. Kiem tra phong hoc phu hop\n";
        cout << "4. Tao du lieu lop hoc phan mau\n";
        cout << "0. Quay lai\n";
        cout << "Nhap lua chon: ";
        cin >> chon;

        switch (chon) {
            case 1:
                themLopHocPhan();
                break;
            case 2:
                hienThiDanhSachLopHocPhan();
                break;
            case 3:
                kiemTraPhongPhuHop();
                break;
            case 4:
                taoLopHocPhanMau();
                break;
            case 0:
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

// Them tiet hoc
void themTietHoc() {
    TietHoc tiet;
    tiet.nhap();

    bool biTrung = false;

    for (int i = 0; i < danhSachTietHoc.size(); i++) {
        if (tiet.trungTiet(danhSachTietHoc[i])) {
            biTrung = true;
            break;
        }
    }

    if (biTrung) {
        cout << "Tiet hoc bi trung voi lich da co!" << endl;
    } else {
        danhSachTietHoc.push_back(tiet);
        cout << "Them tiet hoc thanh cong!" << endl;
    }
}

// Hien thi danh sach tiet hoc
void hienThiDanhSachTietHoc() {
    if (danhSachTietHoc.empty()) {
        cout << "Danh sach tiet hoc dang rong!" << endl;
        return;
    }

    cout << "\n===== DANH SACH TIET HOC =====" << endl;

    for (int i = 0; i < danhSachTietHoc.size(); i++) {
        cout << "\nTiet hoc thu " << i + 1 << ":" << endl;
        danhSachTietHoc[i].hienThi();
    }
}
// Them phong hoc
void themPhongHoc() {
    string ma;
    int sucChua, loai;

    cout << "\n===== THEM PHONG HOC =====\n";

    cout << "Nhap ma phong: ";
    cin >> ws;
    getline(cin, ma);

    do {
        cout << "Nhap suc chua: ";
        if (!(cin >> sucChua)) {
            cout << "Suc chua phai la so nguyen!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            sucChua = 0;
            continue;
        }

        if (sucChua <= 0) {
            cout << "Suc chua phai lon hon 0!\n";
        }
    } while (sucChua <= 0);

    cout << "\nChon loai phong:\n";
    cout << "1. Phong ly thuyet\n";
    cout << "2. Phong may\n";
    cout << "3. Phong may chuyen dung\n";
    cout << "4. Phong thi nghiem\n";
    cout << "Nhap lua chon: ";

    if (!(cin >> loai)) {
        cout << "Lua chon khong hop le!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    PhongHoc* p = NULL;

    switch (loai) {
        case 1:
          	p = new PhongLyThuyet(ma, sucChua);
            break;

        case 2:
            p = new PhongMay(ma, sucChua);
            break;

        case 3:
            p = new PhongMayChuyenDung(ma, sucChua);
            break;

        case 4:
            p = new PhongThiNghiem(ma, sucChua);
            break;

        default:
            cout << "Loai phong khong hop le!\n";
            return;
    }

    quanLy.themPhong(p);
    cacPhongDaCapPhat.push_back(p);

    cout << "Them phong hoc thanh cong!\n";
}

// Hien thi danh sach phong hoc
void hienThiDanhSachPhong() {
    cout << "\n===== DANH SACH PHONG HOC =====\n";
    quanLy.hienThiDanhSachPhong();
}

// Menu phong hoc
void menuPhongHoc() {
    int chon;

    do {
        cout << "\n===== QUAN LY PHONG HOC =====\n";
        cout << "1. Them phong hoc\n";
        cout << "2. Hien thi danh sach phong hoc\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "Nhap lua chon: ";

        if (!(cin >> chon)) {
            cout << "Vui long nhap so!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (chon) {
            case 1:
                themPhongHoc();
                break;

            case 2:
                hienThiDanhSachPhong();
                break;

            case 0:
                cout << "Quay lai menu chinh!\n";
                break;

            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}
void hienThiMenu() {
    cout << "\n========== QUAN LY THOI KHOA BIEU ==========" << endl;
    cout << "1. Quan ly phong hoc" << endl;
    cout << "2. Quan ly lop hoc phan" << endl;
    cout << "3. Quan ly giang vien" << endl;
    cout << "4. Xep lich hoc" << endl;
    cout << "5. Quan ly tiet hoc" << endl;
    cout << "6. Hien thi thoi khoa bieu" << endl;
    cout << "0. Thoat chuong trinh" << endl;
    cout << "============================================" << endl;
    cout << "Nhap lua chon: ";
}
void menuGiangVien() {
    int chon;

    do {
        cout << "\n===== QUAN LY GIANG VIEN =====" << endl;
        cout << "1. Them giang vien" << endl;
        cout << "2. Hien thi danh sach giang vien" << endl;
        cout << "3. Tim giang vien theo ma" << endl;
        cout << "4. Xoa giang vien theo ma" << endl;
        cout << "0. Quay lai menu chinh" << endl;
        cout << "Nhap lua chon: ";

        cin >> chon;

        switch (chon) {
            case 1:
                themGiangVien();
                break;

            case 2:
                hienThiDanhSachGV();
                break;

            case 3:
                timGiangVien();
                break;
            
            case 4:
            	xoaGiangVien();
            	break;

            case 0:
                cout << "Quay lai menu chinh!" << endl;
                break;

            default:
                cout << "Lua chon khong hop le!" << endl;
        }

    } while (chon != 0);
}
void menuTietHoc() {
    int chon;

    do {
        cout << "\n===== QUAN LY TIET HOC =====" << endl;
        cout << "1. Them tiet hoc" << endl;
        cout << "2. Hien thi danh sach tiet hoc" << endl;
        cout << "0. Quay lai menu chinh" << endl;
        cout << "Nhap lua chon: ";

        cin >> chon;

        switch (chon) {
            case 1:
                themTietHoc();
                break;

            case 2:
                hienThiDanhSachTietHoc();
                break;

            case 0:
                cout << "Quay lai menu chinh!" << endl;
                break;

            default:
                cout << "Lua chon khong hop le!" << endl;
        }

    } while (chon != 0);
}
void thucHienXepLich() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Chua co lop hoc phan!\n";
        return;
    }

    if (cacPhongDaCapPhat.empty()) {
        cout << "Chua co phong hoc!\n";
        return;
    }

    int tongLop = danhSachLopHocPhan.size();
    int soLopXet = (tongLop > MAX_LOP) ? MAX_LOP : tongLop;

    int soLopDaXep = boXepLich.xepLich(
        danhSachLopHocPhan,
        cacPhongDaCapPhat
    );

    cout << "\nDa xep duoc " << soLopDaXep
         << "/" << soLopXet << " lop.\n";

    if (tongLop > MAX_LOP) {
        cout << "Luu y: Chi xu ly " << MAX_LOP
             << " lop dau tien.\n";
    }

    cout << "\nDanh sach lop chua xep duoc:\n";
    quanLy.inLopChuaXep(danhSachLopHocPhan);
}
int main() {
    int luaChon;

    do {
        hienThiMenu();
        cin >> luaChon;

        switch (luaChon) {
            case 1:
                menuPhongHoc();
                break;

            case 2:
                menuLopHocPhan();
                break;

            case 3:
                menuGiangVien();
                break;

            case 4:
             	thucHienXepLich();
                break;

            case 5:
    			menuTietHoc();
    			break;

			case 6:
    			menuThoiKhoaBieu();
    			break;

            case 0:
                cout << "Dang thoat chuong trinh..." << endl;
                break;

            default:
                cout << "Lua chon khong hop le!" << endl;
        }

    } while (luaChon != 0);
    for (int i = 0; i < danhSachLopHocPhan.size(); i++) {
    delete danhSachLopHocPhan[i];
	}

	danhSachLopHocPhan.clear();

    return 0;
}
