#ifndef XEPLICH_H
#define XEPLICH_H

#include <vector>
using namespace std;

class LopHocPhan;
class PhongHoc;

const int MAX_LOP = 100;

class XepLich {
protected:
    int soLop;

    bool trungPhongKhiXep(const LopHocPhan* lop, const PhongHoc* phong,
                          const vector<LopHocPhan*>& dsLop) const;
    bool trungGiangVienKhiXep(const LopHocPhan* lop,
                              const vector<LopHocPhan*>& dsLop) const;

public:
    XepLich() : soLop(0) {}
    virtual ~XepLich() {}

    virtual int xepLich(const vector<LopHocPhan*>& dsLop,
                        const vector<PhongHoc*>& dsPhong) = 0;
};

class XepTheoPhongPhuHop : public XepLich {
public:
    int xepLich(const vector<LopHocPhan*>& dsLop,
                const vector<PhongHoc*>& dsPhong) override;
};

class XepTheoGiangVien : public XepLich {
public:
    int xepLich(const vector<LopHocPhan*>& dsLop,
                const vector<PhongHoc*>& dsPhong) override;
};

#endif

