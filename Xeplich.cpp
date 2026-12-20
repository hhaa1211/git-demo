#include "XepLich.h"
#include "LopHocPhan.h"
#include "PhongHoc.h"
#include <iostream>
#include <algorithm>
static bool soSanhLopTheoGV(LopHocPhan* a, LopHocPhan* b) {
    if (!a || !b) return a != NULL;
    if (a->getGiangVien().getMaGV() != b->getGiangVien().getMaGV()) {
        return a->getGiangVien().getMaGV() < b->getGiangVien().getMaGV();
    }
    return a->getTietHoc() < b->getTietHoc();
}
bool XepLich::trungPhongKhiXep(const LopHocPhan* lop, const PhongHoc* phong,
                               const vector<LopHocPhan*>& dsLop) const {
    for (int i = 0; i < (int)dsLop.size(); i++) {
        LopHocPhan* other = dsLop[i];
        if (!other || other == lop || other->getMaPhong().empty()) continue;
        if (other->getMaPhong() == phong->getMaPhong() &&
            other->getTietHoc().trungTiet(lop->getTietHoc())) {
            return true;
        }
    }
    return false;
}

bool XepLich::trungGiangVienKhiXep(const LopHocPhan* lop,
                                   const vector<LopHocPhan*>& dsLop) const {
    for (int i = 0; i < (int)dsLop.size(); i++) {
        LopHocPhan* other = dsLop[i];
        if (!other || other == lop || other->getMaPhong().empty()) continue;
        if (other->getGiangVien().getMaGV() == lop->getGiangVien().getMaGV() &&
            other->getTietHoc().trungTiet(lop->getTietHoc())) {
            return true;
        }
    }
    return false;
}

int XepTheoPhongPhuHop::xepLich(const vector<LopHocPhan*>& dsLop,
                                   const vector<PhongHoc*>& dsPhong) {
    soLop = min((int)dsLop.size(), MAX_LOP);
    for (int i = 0; i < soLop; i++) {
        if (dsLop[i]) dsLop[i]->setMaPhong("");
    }

    int daXep = 0;
    for (int i = 0; i < soLop; i++) {
        LopHocPhan* lop = dsLop[i];
        if (!lop || trungGiangVienKhiXep(lop, dsLop)) continue;

        PhongHoc* totNhat = NULL;
        for (int p = 0; p < (int)dsPhong.size(); p++) {
            PhongHoc* phong = dsPhong[p];
            if (!phong || !lop->kiemTraXep(*phong)) continue;
            if (trungPhongKhiXep(lop, phong, dsLop)) continue;

            if (!totNhat || phong->sucChua() < totNhat->sucChua()) {
                totNhat = phong;
            }
        }

        if (totNhat) {
            lop->setMaPhong(totNhat->getMaPhong());
            daXep++;
        }
    }
    return daXep;
}

int XepTheoGiangVien::xepLich(const vector<LopHocPhan*>& dsLop,
                               const vector<PhongHoc*>& dsPhong) {
    soLop = min((int)dsLop.size(), MAX_LOP);
    for (int i = 0; i < soLop; i++) {
        if (dsLop[i]) dsLop[i]->setMaPhong("");
    }

    // Sap xep lop theo giang vien va tiet hoc de xep lien mach lich GV
    vector<LopHocPhan*> thuTu(dsLop.begin(), dsLop.begin() + soLop);
            sort(thuTu.begin(), thuTu.end(), soSanhLopTheoGV);
    int daXep = 0;
    for (int i = 0; i < soLop; i++) {
        LopHocPhan* lop = thuTu[i];
        if (!lop || trungGiangVienKhiXep(lop, dsLop)) continue;

        for (int p = 0; p < (int)dsPhong.size(); p++) {
            PhongHoc* phong = dsPhong[p];
            if (!phong || !lop->kiemTraXep(*phong)) continue;
            if (trungPhongKhiXep(lop, phong, dsLop)) continue;

            lop->setMaPhong(phong->getMaPhong());
            daXep++;
            break;
        }
    }
    return daXep;
}

