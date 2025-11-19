#include <iostream>
#include <string>
#include <vector>
using namespace std;

class NhanVien {
protected:
    string HoTen;
    string id;
    int days_off;
    int times_punished;
public:
    NhanVien(): HoTen(""), id(""), days_off(0), times_punished(0)  {}
    NhanVien(string fullname, string id, int off = 0,int punish = 0): HoTen(fullname), id(id), days_off(off), times_punished(punish) {}
    virtual ~NhanVien() = default;
    virtual int getStandardSalary() = 0;
    virtual int getBonus() = 0;
    virtual int getSalary() { return getStandardSalary() + getBonus();}
    virtual string getHoTen() { return HoTen; }
    virtual string getId() { return id; }
    virtual int getDayoffs() {return days_off;}
    virtual bool haveBonus(){ return ((days_off < 3) && (times_punished == 0));}
    virtual bool bonusGood() const { return false;}
    virtual bool bonusExcel() const {return false;}
};


class NhanVienVanPhong: public NhanVien {
private:
    int work_days;
public:
    NhanVienVanPhong(string hoten, string id, int days, int off = 0, int punish = 0)
    : NhanVien(hoten, id, off, punish), work_days(days) {}
    virtual ~NhanVienVanPhong() = default;
    virtual int getStandardSalary(){
        return work_days*200000;
    }    
    virtual bool bonusGood(){ return work_days > 23; }
    virtual bool bonusExcel(){ return work_days > 27; }
    virtual int getBonus(){
        if (!haveBonus()) return 0;  
        int standard = getStandardSalary();
        if (bonusExcel()) return static_cast<int>(0.2 * standard);
        if (bonusGood()) return static_cast<int>(0.1 * standard);
        return 0;
    }

};

class NhanVienSanXuat: public NhanVien {
private:
    int num_products;
public:
    NhanVienSanXuat(string hoten, string id, int products, int off = 0, int punished = 0): 
        NhanVien(hoten, id, off, punished), num_products(products) {}
    virtual ~NhanVienSanXuat() = default;

    virtual int getStandardSalary(){
        return num_products*30000;
    }
    virtual bool bonusGood(){ return num_products > 200; }
    virtual bool bonusExcel(){ return num_products > 250; }
    virtual int getBonus(){
        if(!haveBonus()) return 0;
        int standard = getStandardSalary();
        if (bonusExcel()) return static_cast<int>(0.2 * standard);
        if (bonusGood()) return static_cast<int>(0.1 * standard);
        return 0;
    }
};

class NhanVienTiepThi: public NhanVien {
private:
    int num_contracts;
public:
    NhanVienTiepThi(string hoten, string id, int contracts, int off = 0, int punished = 0): 
        NhanVien(hoten, id, off, punished), num_contracts(contracts){}
    virtual ~NhanVienTiepThi(){};

    virtual int getStandardSalary() {
        return num_contracts*500000;
    }
    virtual bool bonusGood(){ return num_contracts > 10; }
    virtual bool bonusExcel(){ return num_contracts > 15; }
    virtual int getBonus() override{
        if (!haveBonus()) return 0;
        int standard = getStandardSalary();
        if (bonusExcel()) return static_cast<int>(0.2 * standard);
        if (bonusGood()) return static_cast<int>(0.1 * standard);
        return 0;
    }
};

class NhanVienQuanLy: public NhanVien {
private:
    vector<NhanVien*> lst;
public:
    NhanVienQuanLy(string hoten, string id, int off = 0, int punished = 0): NhanVien(hoten, id, off, punished) {}
    virtual void addEmployee(NhanVien* employee){
        lst.push_back(employee);
    } 
    virtual ~NhanVienQuanLy(){
        for (auto employee : lst) {
            delete employee;  // Hủy nhân viên con để tránh memory leak
        }
    };
    virtual int getStandardSalary(){
        long long s = 0;
        for (const auto employee: lst){
            s += employee->getStandardSalary();
        }
        return 10000000 + static_cast<int>(s / lst.size());
    }
    
    virtual int getBonus(){
        if (lst.empty()) return 0;
        if (!haveBonus()) return 0;
        int good = 0, excel = 0;
        for (const auto& emp : lst) {
            if (emp->bonusGood())  good++;
            if (emp->bonusExcel()) excel++;
        }
        double good_rate = static_cast<double>(good) / lst.size();
        double excel_rate = static_cast<double>(excel) / lst.size();
        int standard = getStandardSalary();
        if (excel_rate >= 0.7) return static_cast<int>((0.2*standard));  
        if (good_rate >= 0.7)  return static_cast<int>((0.1*standard));
        return 0;
    }
};
int main() {
    // Tạo 4 nhân viên
    NhanVien* vp  = new NhanVienVanPhong("Nguyen Van A", "VP001", 28);     // 28 ngày → xuất sắc
    NhanVien* sx  = new NhanVienSanXuat("Tran Thi B",   "SX001",260, 0, 0); // 260 sp → xuất sắc
    NhanVien* tt  = new NhanVienTiepThi("Le Van C",     "TT001",12, 0, 0);  // 12 hợp đồng → hoàn thành
    NhanVien* vp2 = new NhanVienVanPhong("Pham Thi D",  "VP002", 20);        // 20 ngày → không đạt

    // Tạo quản lý + thêm 4 nhân viên dưới quyền
    NhanVienQuanLy* ql = new NhanVienQuanLy("Hoang Van E", "QL001");
    ql->addEmployee(vp);
    ql->addEmployee(sx);
    ql->addEmployee(tt);
    ql->addEmployee(vp2);

    // In thông tin
    cout << "=== THONG TIN NHAN VIEN ===\n";
    vector<NhanVien*> all = {vp, sx, tt, vp2, ql};
    for (auto nv : all) {
        cout << nv->getId() << " | " << nv->getHoTen()
             << " | Luong chuan: " << nv->getStandardSalary()
             << " | Thuong: " << nv->getBonus()
             << " | Tong: " << nv->getSalary() << endl;
    }

    cout << "\n=== CHI TIET QUAN LY ===\n";
    cout << "Luong trung binh cap duoi: " 
         << (vp->getSalary() + sx->getSalary() + tt->getSalary() + vp2->getSalary()) / 4 << endl;
    cout << "Thuong QL (70% hoan thanh): " << ql->getBonus() << endl;

    // Hủy (destructor sẽ tự delete con)
    delete ql;

    return 0;
}