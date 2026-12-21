#include "XepLich.h"
#include "LopHocPhan.h"
#include "PhongHoc.h"

void XepLich::xoaLichCu(const vector<LopHocPhan*>& dsLop) {
    soLop = (int)dsLop.size();
    if (soLop > MAX_LOP) soLop = MAX_LOP;

    for (int i = 0; i < soLop; i++) {
        if (dsLop[i] != NULL) dsLop[i]->setMaPhong("");
    }
}

bool XepLich::trungPhongKhiXep(const LopHocPhan* lop, const PhongHoc* phong, const vector<LopHocPhan*>& dsLop) const {
    if (lop == NULL || phong == NULL) return false;
    for (int i = 0; i < soLop; i++) {
        LopHocPhan* khac = dsLop[i];
        if (khac != NULL && khac != lop && !khac->getMaPhong().empty() && khac->getMaPhong() == phong->getMaPhong() && khac->getTietHoc().trungTiet(lop->getTietHoc())) {
            return true;
        }
    }
    return false;
}

bool XepLich::trungGiangVienKhiXep(const LopHocPhan* lop, const vector<LopHocPhan*>& dsLop) const {
    if (lop == NULL) return false;
    for (int i = 0; i < soLop; i++) {
        LopHocPhan* khac = dsLop[i];
        if (khac != NULL && khac != lop && !khac->getMaPhong().empty() && khac->getGiangVien().getMaGV() == lop->getGiangVien().getMaGV() && khac->getTietHoc().trungTiet(lop->getTietHoc())) {
            return true;
        }
    }
    return false;
}

bool XepLich::xepMotLop(LopHocPhan* lop, const vector<LopHocPhan*>& dsLop, const vector<PhongHoc*>& dsPhong, bool chonPhongNhoNhat) {
    if (lop == NULL || trungGiangVienKhiXep(lop, dsLop)) return false;

    PhongHoc* chon = NULL;
    for (int p = 0; p < (int)dsPhong.size(); p++) {
        PhongHoc* phong = dsPhong[p];
        if (phong == NULL || !lop->kiemTraXep(*phong) || trungPhongKhiXep(lop, phong, dsLop)) continue;

        if (chon == NULL || (chonPhongNhoNhat && phong->sucChua() < chon->sucChua())) {
            chon = phong;
        }
        if (!chonPhongNhoNhat) break;
    }

    if (chon == NULL) return false;
    lop->setMaPhong(chon->getMaPhong());
    return true;
}

// Chien luoc 1: Duyet tung lop, chon phong hop le co suc chua nho nhat
int XepTheoPhongPhuHop::xepLich(const vector<LopHocPhan*>& dsLop, const vector<PhongHoc*>& dsPhong) {
    xoaLichCu(dsLop);

    int daXep = 0;
    for (int i = 0; i < soLop; i++) {
        if (xepMotLop(dsLop[i], dsLop, dsPhong, true)) daXep++;
    }
    return daXep;
}

// Chien luoc 2: Dua vao mang tinh, sap xep theo ma GV va tiet hoc bang 2 vong for roi xep
int XepTheoGiangVien::xepLich(const vector<LopHocPhan*>& dsLop, const vector<PhongHoc*>& dsPhong) {
    xoaLichCu(dsLop);

    LopHocPhan* thuTu[MAX_LOP];
    for (int i = 0; i < soLop; i++) thuTu[i] = dsLop[i];

    for (int i = 0; i < soLop - 1; i++) {
        for (int j = i + 1; j < soLop; j++) {
            if (thuTu[j] == NULL) continue;
            bool doiCho = (thuTu[i] == NULL);
            if (!doiCho) {
                string gvA = thuTu[i]->getGiangVien().getMaGV();
                string gvB = thuTu[j]->getGiangVien().getMaGV();
                if (gvB < gvA || (gvB == gvA && thuTu[j]->getTietHoc() < thuTu[i]->getTietHoc())) doiCho = true;
            }
            if (doiCho) {
                LopHocPhan* tam = thuTu[i];
                thuTu[i] = thuTu[j];
                thuTu[j] = tam;
            }
        }
    }

    int daXep = 0;
    for (int i = 0; i < soLop; i++) {
        if (xepMotLop(thuTu[i], dsLop, dsPhong, false)) daXep++;
    }
    return daXep;
}
