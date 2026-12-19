
#include "LopHocPhan.h"
#include "PhongHoc.h"
#include <sstream>
#include <algorithm>
#include <iomanip>

// ================= LOP HOC PHAN =================

LopHocPhan::LopHocPhan(string ma, string ten, int siSo,
                       GiangVien gv, TietHoc tiet) {
    maLop = ma;
    tenHocPhan = ten;
    this->siSo = siSo;
    giangVien = gv;
    tietHoc = tiet;
    maPhong = "";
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

const GiangVien& LopHocPhan::getGiangVien() const {
    return giangVien;
}

const TietHoc& LopHocPhan::getTietHoc() const {
    return tietHoc;
}

string LopHocPhan::getMaPhong() const {
    return maPhong;
}

void LopHocPhan::setGiangVien(const GiangVien& gv) {
    giangVien = gv;
}

void LopHocPhan::setTietHoc(const TietHoc& tiet) {
    tietHoc = tiet;
}

void LopHocPhan::setMaPhong(string ma) {
    maPhong = ma;
}

// Hien thi thong tin lop hoc phan
void LopHocPhan::hienThi() const {
    cout << "\nMa lop: " << maLop;
    cout << "\nTen hoc phan: " << tenHocPhan;
    cout << "\nSi so: " << siSo;
    cout << "\nLoai lop: " << loaiLop();

    cout << "\nGiang vien: " << giangVien.getHoTen();
    cout << "\nMa giang vien: " << giangVien.getMaGV();

    cout << "\nMa phong: ";
    if (maPhong.empty())
        cout << "Chua xep";
    else
        cout << maPhong;

    cout << endl;
    tietHoc.hienThi();
}

// Template Method: Kiem tra dieu kien xep lop
bool LopHocPhan::kiemTraXep(const PhongHoc& phong) const {
    // Kiem tra si so hop le
    if (siSo <= 0) {
        return false;
    }

    // Kiem tra suc chua phong
    if (siSo > phong.sucChua()) {
        return false;
    }

    // Kiem tra dieu kien rieng cua tung loai lop
    return kiemTraDieuKienRieng(phong);
}


// ================= LOP LY THUYET =================

LopLyThuyet::LopLyThuyet(string ma, string ten, int siSo,
                         GiangVien gv, TietHoc tiet)
    : LopHocPhan(ma, ten, siSo, gv, tiet) {}

string LopLyThuyet::loaiLop() const {
    return "Ly thuyet";
}

bool LopLyThuyet::kiemTraDieuKienRieng(
    const PhongHoc& phong) const {

    return phong.phuHopVoi(*this);
}


// ================= LOP THUC HANH =================

LopThucHanh::LopThucHanh(string ma, string ten, int siSo,
                         GiangVien gv, TietHoc tiet)
    : LopHocPhan(ma, ten, siSo, gv, tiet) {}

string LopThucHanh::loaiLop() const {
    return "Thuc hanh";
}

bool LopThucHanh::kiemTraDieuKienRieng(
    const PhongHoc& phong) const {

    return phong.phuHopVoi(*this);
}


// ================= THOI KHOA BIEU GIANG VIEN =================
bool soSanhLop(LopHocPhan* a, LopHocPhan* b) {
    return a->getTietHoc() < b->getTietHoc();
}
void inThoiKhoaBieuTheoGiangVien(
    const vector<LopHocPhan*>& dsLop,
    const string& maGV) {

    vector<LopHocPhan*> dsTimDuoc;

    // Tim cac lop do giang vien phu trach
    for (int i = 0; i < dsLop.size(); i++) {
        if (dsLop[i] != NULL &&
            dsLop[i]->getGiangVien().getMaGV() == maGV) {

            dsTimDuoc.push_back(dsLop[i]);
        }
    }

    if (dsTimDuoc.empty()) {
        cout << "\nKhong tim thay lop hoc phan cua giang vien nay!\n";
        return;
    }

    // Sap xep theo ngay hoc va tiet bat dau
  	sort(dsTimDuoc.begin(), dsTimDuoc.end(), soSanhLop);
    cout << "\n========== THOI KHOA BIEU GIANG VIEN ==========\n";
    cout << "Ma giang vien: " << maGV << endl;
    cout << "Ho ten: "
         << dsTimDuoc[0]->getGiangVien().getHoTen() << endl;

    cout << left
         << setw(12) << "Ma lop"
         << setw(25) << "Ten hoc phan"
         << setw(15) << "Loai lop"
         << setw(12) << "Ngay hoc"
         << setw(15) << "Tiet hoc"
         << setw(12) << "Ma phong"
         << endl;

    cout << string(91, '-') << endl;

    for (int i = 0; i < dsTimDuoc.size(); i++) {
        LopHocPhan* lop = dsTimDuoc[i];

        const TietHoc& tiet = lop->getTietHoc();

        stringstream ss;
		ss << tiet.getTietBatDau() << " - "
  		<< tiet.getTietKetThuc();

string tietHocText = ss.str();
        cout << left
             << setw(12) << lop->getMaLop()
             << setw(25) << lop->getTenHocPhan()
             << setw(15) << lop->loaiLop()
             << setw(12) << tiet.getNgayHoc()
             << setw(15) << tietHocText
             << setw(12) << lop->getMaPhong()
             << endl;
    }
}


// ================= DU LIEU MAU =================

void taoDuLieuLopHocPhanMau(
    const vector<GiangVien>& dsGV,
    vector<LopHocPhan*>& dsLop) {

    // Tranh tao du lieu trung lap
    if (!dsLop.empty()) {
        cout << "Danh sach lop hoc phan da co du lieu!\n";
        return;
    }

    GiangVien gv1;
    GiangVien gv2;

    // Lay giang vien tu danh sach co san
    if (dsGV.empty()) {
        gv1 = GiangVien("GV01", "Nguyen Van An");
        gv2 = GiangVien("GV02", "Tran Thi Binh");
    }
    else {
        gv1 = dsGV[0];

        if (dsGV.size() >= 2)
            gv2 = dsGV[1];
        else
            gv2 = dsGV[0];
    }

    // Tao cac lop hoc phan mau
    dsLop.push_back(
        new LopLyThuyet(
            "LHP01",
            "Lap trinh C++",
            45,
            gv1,
            TietHoc("Thu 2", 1, 3)
        )
    );

    dsLop.push_back(
        new LopThucHanh(
            "LHP02",
            "Thuc hanh lap trinh",
            30,
            gv1,
            TietHoc("Thu 3", 4, 6)
        )
    );

    dsLop.push_back(
        new LopLyThuyet(
            "LHP03",
            "Co so du lieu",
            40,
            gv2,
            TietHoc("Thu 5", 1, 3)
        )
    );

    cout << "Da tao du lieu lop hoc phan mau!\n";
}

