#pragma once
#include <iostream>
#include <string>
#include "Date.h"
#include "Employee.h"

using namespace std;

class ChamCong
{
private:
    Employee *NV; // Con trỏ trỏ trực tiếp đến nhân viên (FullTime hoặc PartTime)
    Date Ngay;
    // [FIX] Quy ước TrangThai: 1: Đủ, 2: Nửa, 3: Phép, 4: Không phép, 5: Điểm danh tăng ca (1 công/ca + OT)
    // Trạng thái 1..4 có GioOT = 0; chỉ trạng thái 5 mới có GioOT > 0 (tách riêng với SoGio chuẩn)
    int TrangThai;
    double SoGio;  // Số giờ làm chuẩn trong ngày (FullTime: 8/4/0, PartTime: nhập thực tế)
    double GioOT;  // [FIX] Số giờ tăng ca (chỉ dùng khi TrangThai == 5)
    string GhiChu;

public:
    ChamCong(Employee * = nullptr, const Date & = Date(), const int & = 1,
             const double & = 8.0, const string & = "", const double & = 0.0);
    Employee *get_NV() const;
    void set_NV(Employee *);

    Date get_Ngay() const;
    void set_Ngay(const Date &);

    int get_TrangThai() const;
    void set_TrangThai(const int &);

    double get_SoGio() const;
    void set_SoGio(const double &);

    double get_GioOT() const;
    void set_GioOT(const double &);

    string get_GhiChu() const;
    void set_GhiChu(const string &);

    static bool KiemTraNgayHopLe(const Date &);
    // [FIX] Tạo key duy nhất "MaNV_Ngay/Thang/Nam" phục vụ tra cứu O(1) trong HashCC
    static string TaoKey(const string &mnv, const Date &d);
};

inline bool ChamCong::KiemTraNgayHopLe(const Date &d)
{
    Date now = Date::DateHienTai();
    if (d > now)
    {
        throw string("Không thể chấm công cho ngày trong tương lai (sau ngày hiện tại: " + now.ToString() + ")!");
    }
    int prevMonth = now.get_month() - 1;
    int prevYear = now.get_year();
    if (prevMonth < 1)
    {
        prevMonth = 12;
        prevYear--;
    }
    Date minDate(1, prevMonth, prevYear);
    if (d < minDate)
    {
        throw string("Chỉ được phép chấm công trong tháng này (tháng " + to_string(now.get_month()) + ") và tháng trước (tháng " + to_string(prevMonth) + ")!");
    }
    return true;
}

inline string ChamCong::TaoKey(const string &mnv, const Date &d)
{
    return mnv + "_" + to_string(d.get_day()) + "/" + to_string(d.get_month()) + "/" + to_string(d.get_year());
}

inline ChamCong::ChamCong(Employee *nv, const Date &ngay, const int &tt,
                          const double &gio, const string &gc, const double &gioOT)
    : NV(nv), Ngay(ngay), TrangThai(tt), SoGio(gio), GioOT(gioOT), GhiChu(gc) {}

inline Employee *ChamCong::get_NV() const { return this->NV; }
inline void ChamCong::set_NV(Employee *nv) { this->NV = nv; }

inline Date ChamCong::get_Ngay() const { return this->Ngay; }
inline void ChamCong::set_Ngay(const Date &d)
{
    KiemTraNgayHopLe(d);
    this->Ngay = d;
}

inline int ChamCong::get_TrangThai() const { return this->TrangThai; }
inline void ChamCong::set_TrangThai(const int &tt) { this->TrangThai = tt; }

inline double ChamCong::get_SoGio() const { return this->SoGio; }
inline void ChamCong::set_SoGio(const double &g) { this->SoGio = g; }

inline double ChamCong::get_GioOT() const { return this->GioOT; }
inline void ChamCong::set_GioOT(const double &ot) { this->GioOT = ot; }

inline string ChamCong::get_GhiChu() const { return this->GhiChu; }
inline void ChamCong::set_GhiChu(const string &gc) { this->GhiChu = gc; }

// [FIX] Hàm so sánh key dùng cho Hash<ChamCong> (tương tự FindID của Employee)
inline bool FindCCKey(ChamCong *cc, const string &key)
{
    return cc != nullptr && cc->get_NV() != nullptr &&
           ChamCong::TaoKey(cc->get_NV()->get_mnv(), cc->get_Ngay()) == key;
}