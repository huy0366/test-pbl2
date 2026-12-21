#pragma once
#include "../Models/ChucVu.h"
#include "../Models/Date.h"
#include "../Models/FullTime.h"
#include "../Models/PartTime.h"
#include "../Models/Employee.h"
#include "../DataStructures/Hash.h"
#include "../DataStructures/LinkedList.h"
#include "../Models/MucLuong.h"
#include "../Models/MucLuong_PartTime.h"
#include "../Models/MucLuong_FullTime.h"
#include "../Models/PhongBan.h"
#include "../Models/ViTriViecLam.h"
#include "../Models/ChamCong.h"
#include <sstream>
#include <string>
#include <fstream>
class DataBase
{
private:
    List<PhongBan> *ListPB;
    List<ChucVu> *ListCV;
    List<ViTriViecLam> *ListVTVL;
    List<MucLuong> *ListML;
    List<Employee> *ListEmployee;
    Hash<Employee> *HashEmployee;
    List<ChamCong> *ListCC;
    Hash<ChamCong> *HashCC; // [FIX] Bảng băm tra cứu chấm công O(1) theo key "MaNV_Ngay"
    int soFT, soPT;

public:
    DataBase();
    ~DataBase();
    int get_soFT() const;
    int get_soPT() const;
    // thêm
    void Insert(PhongBan *, Node<PhongBan> * = nullptr);
    void Insert(ChucVu *, Node<ChucVu> * = nullptr);
    void Insert(ViTriViecLam *, Node<ViTriViecLam> * = nullptr);
    void Insert(MucLuong *, Node<MucLuong> * = nullptr);
    void Insert(Employee *, Node<Employee> * = nullptr);
    void Insert(ChamCong *, Node<ChamCong> * = nullptr);

    // xóa
    void Remove(PhongBan *);
    void Remove(ChucVu *);
    void Remove(ViTriViecLam *);
    void Remove(MucLuong *);
    void Remove(Employee *);
    void Remove(ChamCong *);

    // tìm
    PhongBan *FindPB(const string &);
    ChucVu *FindCV(const string &);
    ViTriViecLam *FindVTVL(const string &);
    MucLuong *FindML(const string &, const int &, const string &); // mã VT, bậc, loại nv
    Employee *FindEmployee(const string &);
    ChamCong *FindCC(const string &mnv, const Date &ngay);

    // sửa
    void Repair(PhongBan *);
    void Repair(ChucVu *);
    void Repair(ViTriViecLam *);
    void Repair(MucLuong *);
    void Repair(Employee *);
    void Repair(ChamCong *);
    void Repair_TruongPhong(PhongBan *, Employee *);

    // lấy list
    List<PhongBan> *get_ListPB();
    List<ChucVu> *get_ListCV();
    List<ViTriViecLam> *get_ListVTVL();
    List<MucLuong> *get_ListML();
    List<Employee> *get_ListEmployee();
    List<ChamCong> *get_ListCC();

    // đọc file
    void ReadFilePB(const string & = "data/PhongBan.txt");
    void ReadFileCV(const string & = "data/ChucVu.txt");
    void ReadFileVTVL(const string & = "data/ViTriViecLam.txt");
    void ReadFileML(const string & = "data/MucLuong_FullTime.txt", const string & = "data/MucLuong_PartTime.txt");
    void ReadFileEmployee(const string & = "data/Employee_FullTime.txt", const string & = "data/Employee_PartTime.txt");
    void ReadFileChamCong(const string & = "data/ChamCong.txt");

    // lưu file
    void SaveFilePB(const string & = "data/PhongBan.txt");
    void SaveFileCV(const string & = "data/ChucVu.txt");
    void SaveFileVTVL(const string & = "data/ViTriViecLam.txt");
    void SaveFileML(const string & = "data/MucLuong_FullTime.txt", const string & = "data/MucLuong_PartTime.txt");
    void SaveFileEmployee(const string & = "data/Employee_FullTime.txt", const string & = "data/Employee_PartTime.txt");
    void SaveFileChamCong(const string & = "data/ChamCong.txt");

    // đọc all
    void ReadAll();
    // lưu all
    void SaveAll();
};

DataBase::DataBase() : soFT(0), soPT(0)
{
    this->ListPB = new List<PhongBan>();
    this->ListCV = new List<ChucVu>();
    this->ListVTVL = new List<ViTriViecLam>();
    this->ListML = new List<MucLuong>();
    this->ListEmployee = new List<Employee>();
    this->HashEmployee = new Hash<Employee>(101);
    this->ListCC = new List<ChamCong>();
    this->HashCC = new Hash<ChamCong>(2003); // [FIX] Số nguyên tố lớn để giảm đụng độ hash
}

DataBase::~DataBase()
{
    delete ListPB;
    delete ListCV;
    delete ListVTVL;
    delete ListML;
    delete ListEmployee;
    delete HashEmployee; // [FIX] Bổ sung giải phóng HashEmployee
    delete ListCC;
    delete HashCC;       // [FIX] Giải phóng HashCC
}

int DataBase::get_soFT() const { return soFT; }
int DataBase::get_soPT() const { return soPT; }

// p = null thì insert đầu
void DataBase::Insert(PhongBan *pb, Node<PhongBan> *p)
{
    if (pb != nullptr)
        if (p == nullptr)
            this->ListPB->insert(pb);
        else
            this->ListPB->insert(pb, p);
}
void DataBase::Insert(ChucVu *cv, Node<ChucVu> *p)
{
    if (cv != nullptr)
        if (p == nullptr)
            this->ListCV->insert(cv);
        else
            this->ListCV->insert(cv, p);
}
void DataBase::Insert(ViTriViecLam *vt, Node<ViTriViecLam> *p)
{
    if (vt != nullptr)
        if (p == nullptr)
            this->ListVTVL->insert(vt);
        else
            this->ListVTVL->insert(vt, p);
}
void DataBase::Insert(MucLuong *ml, Node<MucLuong> *p)
{
    if (ml != nullptr)
        if (p == nullptr)
            this->ListML->insert(ml);
        else
            this->ListML->insert(ml, p);
}
void DataBase::Insert(Employee *e, Node<Employee> *p)
{
    if (e->get_ChucVu()->get_MaChucVu() == "CV10" && e->get_PhongBan()->get_TruongPhong() == nullptr)
        e->get_PhongBan()->set_TruongPhong(e);
    if (e != nullptr)
    {
        if (p == nullptr)
            this->ListEmployee->insert(e);
        else
            this->ListEmployee->insert(e, p);
        this->HashEmployee->insert(e->get_mnv(), e);
        if (e->get_LoaiNV() == "FullTime")
            ++soFT;
        else if (e->get_LoaiNV() == "PartTime")
            ++soPT;
        if (e->get_PhongBan() != nullptr)
            e->get_PhongBan()->ThemNV(e);
        if (e->get_ChucVu() != nullptr)
            e->get_ChucVu()->ThemNV(e);
        if (e->get_ViTri() != nullptr)
            e->get_ViTri()->ThemNV(e);
    }
}
void DataBase::Insert(ChamCong *cc, Node<ChamCong> *p)
{
    if (cc != nullptr)
    {
        if (p == nullptr)
            this->ListCC->insert(cc);
        else
            this->ListCC->insert(cc, p);
        // [FIX] Đồng bộ chèn vào HashCC để FindCC đạt O(1)
        if (this->HashCC != nullptr && cc->get_NV() != nullptr)
        {
            this->HashCC->insert(ChamCong::TaoKey(cc->get_NV()->get_mnv(), cc->get_Ngay()), cc);
        }
    }
}

void DataBase::Remove(PhongBan *pb)
{
    Node<PhongBan> *p = this->ListPB->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data == pb)
        {
            this->ListPB->remove_item(p);
            break;
        }
        p = p->Next;
    }
}
void DataBase::Remove(ChucVu *cv)
{
    Node<ChucVu> *p = this->ListCV->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data == cv)
        {
            this->ListCV->remove_item(p);
            break;
        }
        p = p->Next;
    }
}
void DataBase::Remove(ViTriViecLam *vt)
{
    Node<ViTriViecLam> *p = this->ListVTVL->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data == vt)
        {
            this->ListVTVL->remove_item(p);
            break;
        }
        p = p->Next;
    }
}
void DataBase::Remove(MucLuong *ml)
{
    Node<MucLuong> *p = this->ListML->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data == ml)
        {
            this->ListML->remove_item(p);
            break;
        }
        p = p->Next;
    }
}
void DataBase::Remove(Employee *e)
{
    if (e == nullptr)
        return;

    if (this->ListCC != nullptr)
    {
        Node<ChamCong> *cc = this->ListCC->get_header()->Next;
        while (cc != nullptr)
        {
            Node<ChamCong> *next = cc->Next;
            if (cc->Data != nullptr && cc->Data->get_NV() == e)
            {
                // [FIX] Gỡ khỏi HashCC trước khi delete để tránh con trỏ treo
                if (this->HashCC != nullptr)
                {
                    this->HashCC->erase(ChamCong::TaoKey(e->get_mnv(), cc->Data->get_Ngay()), FindCCKey);
                }
                delete cc->Data;
                this->ListCC->remove_item(cc);
            }
            cc = next;
        }
    }

    this->HashEmployee->erase(e->get_mnv(), FindID);
    if (e->get_LoaiNV() == "FullTime")
        --soFT;
    else if (e->get_LoaiNV() == "PartTime")
        --soPT;
    Node<Employee> *p = this->ListEmployee->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data == e)
        {
            this->ListEmployee->remove_item(p);
            break;
        }
        p = p->Next;
    }

    PhongBan *pb = e->get_PhongBan();
    if (pb != nullptr)
    {
        if (pb->get_TruongPhong() == e)
            pb->set_TruongPhong(nullptr);
        pb->XoaNV(e);
    }
    ViTriViecLam *vt = e->get_ViTri();
    if (vt != nullptr)
        vt->XoaNV(e);
    ChucVu *cv = e->get_ChucVu();
    if (cv != nullptr)
        cv->XoaNV(e);
}
void DataBase::Remove(ChamCong *cc)
{
    if (cc == nullptr || this->ListCC == nullptr)
        return;
    // [FIX] Gỡ khỏi HashCC đồng thời khi xóa khỏi ListCC
    if (this->HashCC != nullptr && cc->get_NV() != nullptr)
    {
        this->HashCC->erase(ChamCong::TaoKey(cc->get_NV()->get_mnv(), cc->get_Ngay()), FindCCKey);
    }
    Node<ChamCong> *p = this->ListCC->find_ptr(cc);
    if (p != nullptr)
        this->ListCC->remove_item(p);
}

PhongBan *DataBase::FindPB(const string &ma)
{
    Node<PhongBan> *p = this->ListPB->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr && p->Data->get_MaPhongBan() == ma)
        {
            return p->Data;
        }
        p = p->Next;
    }
    return nullptr;
}
ChucVu *DataBase::FindCV(const string &ma)
{
    Node<ChucVu> *p = this->ListCV->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr && p->Data->get_MaChucVu() == ma)
        {
            return p->Data;
        }
        p = p->Next;
    }
    return nullptr;
}
ViTriViecLam *DataBase::FindVTVL(const string &ma)
{
    Node<ViTriViecLam> *p = this->ListVTVL->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr && p->Data->get_MaVTVL() == ma)
        {
            return p->Data;
        }
        p = p->Next;
    }
    return nullptr;
}
MucLuong *DataBase::FindML(const string &maVT, const int &bac, const string &loaiNV)
{
    if (this->ListML == nullptr)
        return nullptr;

    Node<MucLuong> *p = this->ListML->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr)
        {
            // MucLuong *ml = dynamic_cast<MucLuong *>(p->Data);
            if (p->Data != nullptr)
            {
                if (p->Data->get_Ma_VTVL() == maVT &&
                    p->Data->get_Bac_VTVL() == bac &&
                    p->Data->get_Loai_NV() == loaiNV)
                {
                    return p->Data;
                }
            }
        }
        p = p->Next;
    }
    return nullptr;
}
Employee *DataBase::FindEmployee(const string &ma)
{
    return this->HashEmployee->find(ma, FindID);
}
ChamCong *DataBase::FindCC(const string &mnv, const Date &ngay)
{
    // [FIX] Tra cứu O(1) qua HashCC thay vì duyệt tuyến tính O(N) trên ListCC
    if (this->HashCC == nullptr)
        return nullptr;
    return this->HashCC->find(ChamCong::TaoKey(mnv, ngay), FindCCKey);
}

void DataBase::Repair(PhongBan *pb)
{
    PhongBan *pb_old = this->FindPB(pb->get_MaPhongBan());
    if (pb_old == nullptr)
        return;
    pb_old->set_TenPhongBan(pb->get_TenPhongBan());
    pb_old->set_NgayThanhLap(pb->get_NgayThanhLap());
}
void DataBase::Repair(ChucVu *cv)
{
    ChucVu *cv_old = this->FindCV(cv->get_MaChucVu());
    if (cv_old == nullptr)
        return;
    cv_old->set_TenChucVu(cv->get_TenChucVu());
    cv_old->set_PhuCap(cv->get_PhuCap());
}
void DataBase::Repair(ViTriViecLam *vt)
{
    ViTriViecLam *vt_old = this->FindVTVL(vt->get_MaVTVL());
    if (vt_old == nullptr)
        return;
    vt_old->set_TenVTVL(vt->get_TenVTVL());
}
void DataBase::Repair(MucLuong *ml)
{
    MucLuong *ml_old = this->FindML(ml->get_Ma_VTVL(), ml->get_Bac_VTVL(), ml->get_Loai_NV());
    if (ml_old == nullptr)
        return;
    ml_old->set_Luong(ml->get_Luong());
}
void DataBase::Repair(Employee *e)
{
    Employee *e_old = FindEmployee(e->get_mnv());
    if (e_old == nullptr)
        return;

    // gỡ khỏi danh sách cũ
    if (e_old->get_PhongBan())
        e_old->get_PhongBan()->XoaNV(e_old);
    if (e_old->get_ChucVu())
        e_old->get_ChucVu()->XoaNV(e_old);
    if (e_old->get_ViTri())
        e_old->get_ViTri()->XoaNV(e_old);

    e_old->set_name(e->get_name());
    e_old->set_sex(e->get_sex());
    e_old->set_NgaySinh(e->get_NgaySinh());
    e_old->set_NgayLamViec(e->get_NgayLamViec());
    // e_old->get_PhongBan()->set_TruongPhong(nullptr);
    // e_old->set_PhongBan(e->get_PhongBan());
    // if (e->get_ChucVu()->get_MaChucVu() == "CV10")
    //     e->get_PhongBan()->set_TruongPhong(e);
    // e_old->set_ChucVu(e->get_ChucVu());
    PhongBan *pbOld = e_old->get_PhongBan();
    if (pbOld != nullptr && pbOld->get_TruongPhong() == e_old)
        pbOld->set_TruongPhong(nullptr);

    e_old->set_PhongBan(e->get_PhongBan());
    e_old->set_ChucVu(e->get_ChucVu());
    if (e_old->get_PhongBan() != nullptr &&
        e_old->get_ChucVu() != nullptr &&
        e_old->get_ChucVu()->get_MaChucVu() == "CV10")
    {
        e_old->get_PhongBan()->set_TruongPhong(e_old);
    }
    e_old->set_ViTri(e->get_ViTri());
    e_old->set_BacViTri(e->get_BacViTri());
    e_old->set_Thuong(e->get_Thuong());
    if (FullTime *ft_old = dynamic_cast<FullTime *>(e_old))
    {
        if (FullTime *ft_new = dynamic_cast<FullTime *>(e))
        {
            ft_old->set_HeSo(ft_old->tinhHS());
        }
    }

    // thêm vào danh sách mới
    if (e_old->get_PhongBan())
        e_old->get_PhongBan()->ThemNV(e_old);
    if (e_old->get_ChucVu())
        e_old->get_ChucVu()->ThemNV(e_old);
    if (e_old->get_ViTri())
        e_old->get_ViTri()->ThemNV(e_old);
}
void DataBase::Repair(ChamCong *cc)
{
    if (cc == nullptr || cc->get_NV() == nullptr)
        return;
    ChamCong *cc_old = this->FindCC(cc->get_NV()->get_mnv(), cc->get_Ngay());
    if (cc_old == nullptr)
        return;
    cc_old->set_TrangThai(cc->get_TrangThai());
    cc_old->set_SoGio(cc->get_SoGio());
    cc_old->set_GioOT(cc->get_GioOT()); // [FIX] Cập nhật thêm GioOT
    cc_old->set_GhiChu(cc->get_GhiChu());
}

void DataBase::Repair_TruongPhong(PhongBan *PB, Employee *E)
{
    if (E->get_LoaiNV() == "PT")
    {
        throw "Khong the lam truong phong";
    }
    else
    {
        PB->set_TruongPhong(E);
    }
}

List<PhongBan> *DataBase::get_ListPB()
{
    return this->ListPB;
}
List<ChucVu> *DataBase::get_ListCV()
{
    return this->ListCV;
}
List<ViTriViecLam> *DataBase::get_ListVTVL()
{
    return this->ListVTVL;
}
List<MucLuong> *DataBase::get_ListML()
{
    return this->ListML;
}
List<Employee> *DataBase::get_ListEmployee()
{
    return this->ListEmployee;
}
List<ChamCong> *DataBase::get_ListCC()
{
    return this->ListCC;
}

void DataBase::ReadFilePB(const string &filePath)
{
    ifstream file(filePath);
    if (!file.is_open())
        return;

    string line;
    while (getline(file, line))
    {
        string maPB, tenPB, ngay, maNV;
        stringstream ss(line);
        getline(ss, maPB, '\t');
        getline(ss, tenPB, '\t');
        getline(ss, ngay, '\t');
        getline(ss, maNV, '\t');
        Date ngayTL(ngay);
        this->Insert(new PhongBan(maPB, tenPB, ngayTL));
    }
    file.close();
}
void DataBase::ReadFileCV(const string &filePath)
{
    ifstream file(filePath);
    if (!file.is_open())
        return;

    string line;
    while (getline(file, line))
    {
        if (line.empty())
            continue;

        string maCV, tenCV, temp;
        double PC = 0;

        stringstream ss(line);
        ss >> maCV;

        while (ss >> temp)
        {
            if (isdigit((unsigned char)temp[0]))
            {
                PC = stod(temp);
                break;
            }
            if (!tenCV.empty())
                tenCV += " ";
            tenCV += temp;
        }
        this->Insert(new ChucVu(maCV, tenCV, PC));
    }
    file.close();
}
void DataBase::ReadFileVTVL(const string &filePath)
{
    ifstream file(filePath);
    if (!file.is_open())
        return;

    string line;
    while (getline(file, line))
    {
        string maVT;
        string tenVT;
        if (line.empty())
            continue;

        stringstream ss(line);

        ss >> maVT;
        ss >> ws;
        getline(ss, tenVT);
        this->Insert(new ViTriViecLam(maVT, tenVT));
    }
    file.close();
}
void DataBase::ReadFileML(const string &filePath1, const string &filePath2)
{
    ifstream file1(filePath1);
    if (!file1.is_open())
        return;

    string line;
    while (getline(file1, line))
    {
        string MaVTVL;
        int bac;
        double luong;
        if (line.empty())
            continue;

        stringstream ss(line);
        ss >> MaVTVL;
        ss >> bac;
        ss >> luong;
        ViTriViecLam *VTVL = FindVTVL(MaVTVL);
        this->Insert(new MucLuong_FullTime(VTVL, bac, luong));
    }
    file1.close();
    ifstream file2(filePath2);
    if (!file2.is_open())
        return;

    while (getline(file2, line))
    {
        string MaVTVL;
        int bac;
        double luong;
        if (line.empty())
            continue;

        stringstream ss(line);
        ss >> MaVTVL;
        ss >> bac;
        ss >> luong;
        ViTriViecLam *VTVL = FindVTVL(MaVTVL);
        this->Insert(new MucLuong_PartTime(VTVL, bac, luong));
    }
    file2.close();
}
void DataBase::ReadFileEmployee(const string &filePath1, const string &filePath2) // 1 full  2part
{
    // full
    ifstream file1(filePath1);
    if (!file1.is_open())
        return;

    string line;
    while (getline(file1, line))
    {
        string mnv, hoTen, ngay1, gioiTinh, maChucVu, maViTri, maPhongBan, ngay2;
        int bac;
        int thuong;
        // fulltime
        double songaycong;
        double heSoLuong = 1.0;
        stringstream ss(line);
        getline(ss, mnv, '\t');
        getline(ss, hoTen, '\t');
        getline(ss, ngay1, '\t');
        getline(ss, gioiTinh, '\t');
        getline(ss, maChucVu, '\t');
        getline(ss, maViTri, '\t');
        getline(ss, maPhongBan, '\t');
        getline(ss, ngay2, '\t');
        ss >> bac >> thuong >> songaycong >> heSoLuong;
        Date ngaySinh(ngay1);
        Date ngayVaoLam(ngay2);
        PhongBan *pb = FindPB(maPhongBan);
        ViTriViecLam *vt = FindVTVL(maViTri);
        ChucVu *cv = FindCV(maChucVu);
        FullTime *e = new FullTime(mnv, hoTen, ngaySinh, gioiTinh, cv, vt, pb, ngayVaoLam, bac, thuong, songaycong, heSoLuong);
        this->Insert(e);
    }
    file1.close();

    // part
    ifstream file2(filePath2);
    if (!file2.is_open())
        return;

    while (getline(file2, line))
    {
        string mnv, hoTen, ngay1, gioiTinh, maChucVu, maViTri, maPhongBan, ngay2;
        int bac;
        int thuong;
        double tglam;
        stringstream ss(line);
        getline(ss, mnv, '\t');
        getline(ss, hoTen, '\t');
        getline(ss, ngay1, '\t');
        getline(ss, gioiTinh, '\t');
        getline(ss, maChucVu, '\t');
        getline(ss, maViTri, '\t');
        getline(ss, maPhongBan, '\t');
        getline(ss, ngay2, '\t');
        ss >> bac >> thuong >> tglam;

        Date ngaySinh(ngay1);
        Date ngayVaoLam(ngay2);
        PhongBan *pb = FindPB(maPhongBan);
        ViTriViecLam *vt = FindVTVL(maViTri);
        ChucVu *cv = FindCV(maChucVu);
        PartTime *e = new PartTime(mnv, hoTen, ngaySinh, gioiTinh, cv, vt, pb, ngayVaoLam, bac, thuong, tglam);
        this->Insert(e);
    }
    file2.close();
}
void DataBase::ReadFileChamCong(const string &filePath)
{
    ifstream file(filePath);
    if (!file.is_open())
        return;
    string line;
    while (getline(file, line))
    {
        // Bỏ ký tự \r cuối dòng nếu file lưu theo chuẩn Windows (CRLF)
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;

        // [FIX] Đếm số dấu Tab để tương thích cả file cũ (5 cột) và file mới (6 cột có GioOT)
        int tabCount = 0;
        for (char c : line)
            if (c == '\t')
                tabCount++;

        stringstream ss(line);
        string mnv, strNgay, strTT, strGio, strGioOT, ghiChu;
        getline(ss, mnv, '\t');
        getline(ss, strNgay, '\t');
        getline(ss, strTT, '\t');
        getline(ss, strGio, '\t');

        double gioOT = 0.0;
        if (tabCount >= 5)
        {
            // Định dạng mới: MaNV \t Ngay \t TrangThai \t SoGio \t GioOT \t GhiChu
            getline(ss, strGioOT, '\t');
            getline(ss, ghiChu);
            gioOT = atof(strGioOT.c_str());
        }
        else
        {
            // Định dạng cũ: MaNV \t Ngay \t TrangThai \t SoGio \t GhiChu
            getline(ss, ghiChu);
        }

        // Tìm con trỏ nhân viên tương ứng
        Employee *e = this->FindEmployee(mnv);
        if (e != nullptr)
        {
            Date d(strNgay);
            int tt = atoi(strTT.c_str());
            double gio = atof(strGio.c_str());

            // [FIX] Tự động chuyển đổi bản ghi từ file cũ (5 cột) có TrangThai == 5 sang mô hình 6 cột
            if (tabCount < 5 && tt == 5)
            {
                gioOT = gio;
                gio = (e->get_LoaiNV() == "FullTime") ? 8.0 : 4.0;
            }
            // Đảm bảo trạng thái 1..4 không có giờ OT
            if (tt != 5)
                gioOT = 0.0;
            this->Insert(new ChamCong(e, d, tt, gio, ghiChu, gioOT));
        }
    }
    file.close();
}

void DataBase::SaveFilePB(const string &filePath)
{
    ofstream file(filePath);
    if (!file.is_open())
    {
        cout << "Khong the ghi file: " << filePath << endl;
        return;
    }
    Node<PhongBan> *p = this->ListPB->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr)
            file << p->Data->get_MaPhongBan() << "\t" << p->Data->get_TenPhongBan() << "\t" << p->Data->get_NgayThanhLap() << "\n";
        p = p->Next;
    }
    file.close();
}
void DataBase::SaveFileCV(const string &filePath)
{
    ofstream file(filePath);
    if (!file.is_open())
    {
        cout << "Khong the ghi file: " << filePath << endl;
        return;
    }
    Node<ChucVu> *p = this->ListCV->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr)
            file << p->Data->get_MaChucVu() << "\t"
                 << p->Data->get_TenChucVu() << "\t"
                 << (long long)p->Data->get_PhuCap() << "\n";
        p = p->Next;
    }
    file.close();
}
void DataBase::SaveFileVTVL(const string &filePath)
{
    ofstream file(filePath);
    if (!file.is_open())
    {
        cout << "Khong the ghi file: " << filePath << endl;
        return;
    }
    Node<ViTriViecLam> *p = ListVTVL->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr)
            file << p->Data->get_MaVTVL() << "\t" << p->Data->get_TenVTVL() << "\n";
        p = p->Next;
    }
    file.close();
}
void DataBase::SaveFileML(const string &filePath1, const string &filePath2) // 1 full, 2 part
{
    ofstream file1(filePath1);
    ofstream file2(filePath2);
    if (!file1.is_open() || !file2.is_open())
    {
        cout << "Khong the ghi file muc luong" << endl;
        return;
    }

    Node<MucLuong> *p = ListML->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data->get_Loai_NV() == "FullTime")
        {
            file1 << p->Data->get_Ma_VTVL() << "\t"
                  << p->Data->get_Bac_VTVL() << "\t"
                  << (long long)p->Data->get_Luong() << "\n";
        }
        else // if (p->Data->get_Loai_NV() == "PartTime")
        {
            file2 << p->Data->get_Ma_VTVL() << "\t"
                  << p->Data->get_Bac_VTVL() << "\t"
                  << (long long)p->Data->get_Luong() << "\n";
        }
        p = p->Next;
    }
    file1.close();
    file2.close();
}
void DataBase::SaveFileEmployee(const string &filePath1, const string &filePath2)
{
    ofstream file1(filePath1);
    ofstream file2(filePath2);
    if (!file1.is_open() || !file2.is_open())
    {
        cout << "Khong the ghi file nhan vien" << endl;
        return;
    }
    Node<Employee> *p = ListEmployee->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data->get_LoaiNV() == "FullTime")
        {
            FullTime *ft = dynamic_cast<FullTime *>(p->Data);
            file1
                << ft->get_mnv() << "\t" << ft->get_name() << "\t"
                << ft->get_NgaySinh().ToString() << "\t" << ft->get_sex() << "\t"
                << ft->get_ChucVu()->get_MaChucVu() << "\t"
                << ft->get_ViTri()->get_MaVTVL() << "\t"
                << ft->get_PhongBan()->get_MaPhongBan() << "\t"
                << ft->get_NgayLamViec().ToString() << "\t"
                << ft->get_BacViTri() << "\t"
                << ft->get_Thuong() << "\t"
                << ft->get_SoNgayCong() << "\t"
                << ft->get_HeSo() << "\n";
        }
        else if (p->Data->get_LoaiNV() == "PartTime")
        {
            PartTime *pt = dynamic_cast<PartTime *>(p->Data);
            file2 << pt->get_mnv() << "\t" << pt->get_name() << "\t"
                  << pt->get_NgaySinh().ToString() << "\t" << pt->get_sex() << "\t"
                  << pt->get_ChucVu()->get_MaChucVu() << "\t"
                  << pt->get_ViTri()->get_MaVTVL() << "\t"
                  << pt->get_PhongBan()->get_MaPhongBan() << "\t"
                  << pt->get_NgayLamViec().ToString() << "\t"
                  << pt->get_BacViTri() << "\t"
                  << pt->get_Thuong() << "\t"
                  << pt->get_TimeWork() << "\n";
        }
        p = p->Next;
    }
    file1.close();
    file2.close();
}
void DataBase::SaveFileChamCong(const string &filePath)
{
    ofstream file(filePath);
    if (!file.is_open())
    {
        cout << "Khong the ghi file cham cong: " << filePath << endl;
        return;
    }
    Node<ChamCong> *p = this->ListCC->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr && p->Data->get_NV() != nullptr)
        {
            // [FIX] Làm sạch ghi chú (tránh ký tự Tab/xuống dòng làm vỡ cấu trúc file)
            string gc = p->Data->get_GhiChu();
            for (char &ch : gc)
            {
                if (ch == '\t' || ch == '\r' || ch == '\n')
                    ch = ' ';
            }
            // [FIX] Ghi thêm cột GioOT (định dạng 6 cột)
            file << p->Data->get_NV()->get_mnv() << "\t"
                 << p->Data->get_Ngay().ToString() << "\t"
                 << p->Data->get_TrangThai() << "\t"
                 << p->Data->get_SoGio() << "\t"
                 << p->Data->get_GioOT() << "\t"
                 << gc << "\n";
        }
        p = p->Next;
    }
    file.close();
}

void DataBase::ReadAll()
{
    this->ReadFilePB();
    this->ReadFileCV();
    this->ReadFileVTVL();
    this->ReadFileML();
    this->ReadFileEmployee();
    this->ReadFileChamCong();
}
void DataBase::SaveAll()
{
    this->SaveFilePB();
    this->SaveFileCV();
    this->SaveFileVTVL();
    this->SaveFileML();
    this->SaveFileEmployee();
    this->SaveFileChamCong();
}

inline long long FullTime::get_ThucLinh(const long long &lcb, double ngayCong, double gioOT, long long &tienOT)
{
    tienOT = 0;
    if (lcb <= 0)
        return 0;
    // Lương 1 giờ OT = (lcb / (26 ngày * 8h)) * 1.5 = (lcb / 208.0) * 1.5
    tienOT = (long long)(gioOT * (lcb / 208.0) * 1.5);
    long long phuCap = (this->CV != nullptr) ? this->CV->get_PhuCap() : 0;
    long long luongCong = (long long)((lcb * ngayCong) / 26.0 * this->HeSo);
    long long thucLinh = luongCong + tienOT + this->Thuong + phuCap;
    return thucLinh;
}

inline long long FullTime::get_ThucLinh(const long long &lcb)
{
    long long tienOT = 0;
    return this->get_ThucLinh(lcb, this->SoNgayCong, 0.0, tienOT);
}

inline long long PartTime::get_ThucLinh(const long long &luonggio, double gioChuan, double gioOT, long long &tienOT)
{
    tienOT = 0;
    if (luonggio <= 0)
        return 0;
    // Lương làm thêm giờ PartTime = gioOT * luonggio * 1.5
    tienOT = (long long)(gioOT * luonggio * 1.5);
    long long phuCap = (this->CV != nullptr) ? this->CV->get_PhuCap() : 0;
    long long luongChuan = (long long)(gioChuan * luonggio);
    long long thucLinh = luongChuan + tienOT + this->Thuong + phuCap;
    return thucLinh;
}

inline long long PartTime::get_ThucLinh(const long long &luonggio)
{
    long long tienOT = 0;
    return this->get_ThucLinh(luonggio, this->Time_Work, 0.0, tienOT);
}

bool PhongBan::ThemNV(Employee *e)
{
    if (e == nullptr)
        return 0;
    this->L->insert(e);
    if (e->get_sex() == "Nam")
    {
        this->nam++;
    }
    else
    {
        this->nu++;
    }
    return 1;
}
bool PhongBan::XoaNV(Employee *e)
{
    Node<Employee> *p = this->L->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data == e)
        {
            if (e->get_sex() == "Nam")
            {
                this->nam--;
            }
            else
            {
                this->nu--;
            }
            this->L->remove_item(p);
            return 1;
        }
        p = p->Next;
    }
    return 0;
}