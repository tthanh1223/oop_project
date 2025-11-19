#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;
class MachDien {
public:
    virtual float tinhTongTro() = 0 ;
    virtual void hienThi() = 0;
};

class DienTro: public MachDien {
private:
    string ten;
    float value;
public:
    DienTro(): ten(""), value(0){};
    DienTro(string ten, float val = 0): ten(ten), value(val){};
    virtual float tinhTongTro(){
        return value;
    }
    virtual void hienThi(){
        cout << ten ;
    }
    void setValue(float v) { value = v; }
    string getName() const { return ten; }

};

class MachNoiTiep: public MachDien {
public:
    vector<MachDien*> lst;
    MachNoiTiep(): lst({}) {}
    void addResistor(MachDien* m){
        lst.push_back(m);
    }
    virtual float tinhTongTro(){
        float s = 0;
        for (auto& r: lst){
            s += r->tinhTongTro();
        }
        return s;
    }
    virtual void hienThi(){
        cout << "(";
        for (int i = 0; i < lst.size(); i++){
            lst[i]->hienThi();
            if (i != lst.size() - 1)
                cout << " + ";
        }
        cout << ")";
    }
};

class MachSongSong: public MachDien {
public:
    vector<MachDien*> lst;

    MachSongSong(): lst({}) {}
    void addResistor(MachDien* m){
        lst.push_back(m);
    }
    virtual float tinhTongTro(){
        float s = 0;
        for (const auto r: lst){
            s += static_cast<float>(1.0f/r->tinhTongTro());
        }
        return static_cast<float>(1/s);
    }
    virtual void hienThi(){
        cout << "(";
        for (int i = 0; i < lst.size(); i++){
            lst[i]->hienThi();
            if (i != lst.size() - 1)
                cout << " - ";
        }
        cout << ")";
    }
};

class MachParser{
private:
    // Hàm phụ: duyệt cây và thu thập tên
    void collectNames(MachDien* node, vector<string>& names) {
        auto* dt = dynamic_cast<DienTro*>(node);
        if (dt) {
            names.push_back(dt->getName());
            return;
        }

        // Nếu là MachNoiTiep hoặc MachSongSong
        auto* nt = dynamic_cast<MachNoiTiep*>(node);
        auto* ss = dynamic_cast<MachSongSong*>(node);

        if (nt) {
            for (auto p : nt->lst) collectNames(p, names);
        } else if (ss) {
            for (auto p : ss->lst) collectNames(p, names);
        }
    }

    // Hàm phụ: duyệt cây và gán giá trị
    void assignValues(MachDien* node, const map<string, float>& values) {
        auto* dt = dynamic_cast<DienTro*>(node);
        if (dt) {
            dt->setValue(values.at(dt->getName()));
            return;
        }

        auto* nt = dynamic_cast<MachNoiTiep*>(node);
        auto* ss = dynamic_cast<MachSongSong*>(node);

        if (nt) {
            for (auto p : nt->lst) assignValues(p, values);
        } else if (ss) {
            for (auto p : ss->lst) assignValues(p, values);
        }
    }
public:
    MachDien* parse(const string& str, int& i) {
        if (str[i] == '(') {
            i++;
            vector<MachDien*> elements;
            vector<char> operators;
            while (str[i] != ')') {
                if (str[i] == '(') {
                    elements.push_back(parse(str, i));
                } else if (isalpha(str[i])) {
                    string ten;
                    while (i < str.size() && isalnum(str[i])) ten += str[i++];
                    elements.push_back(new DienTro(ten));
                    continue;
                } else if (str[i] == '+' || str[i] == '-'){
                    operators.push_back(str[i]);
                }
                i++;
            }
            // Xác định loại mạch
            MachDien* m;
            if (!operators.empty() && operators[0] == '+') {
                auto *mn = new MachNoiTiep();
                for (auto e: elements) mn -> addResistor(e);
                m = mn;
            } else {
                auto *ms = new MachSongSong();
                for (auto e: elements) ms -> addResistor(e);
                m = ms;
            }
            return m;
        } else if (isalpha(str[i])) {
            string ten;
            while (i < str.size() && isalnum(str[i])) ten += str[i++];
            return new DienTro(ten);
        }
        return nullptr;
    }
    MachDien* parseAndInput(const string& str) {
        int i = 0;
        MachDien* circuit = parse(str, i);

        if (!circuit) return nullptr;

        // 1. Thu thập tên
        vector<string> names;
        collectNames(circuit, names);

        // Loại trùng
        sort(names.begin(), names.end());
        auto it = unique(names.begin(), names.end());
        names.resize(it - names.begin());

        // 2. Nhập giá trị
        map<string, float> values;
        cout << "\nNhap gia tri dien tro (Ohm):\n";
        for (const auto& name : names) {
            float v;
            cout << name << " = ";
            while (!(cin >> v) || v < 0) {
                cout << "  -> Loi! Nhap lai: ";
                cin.clear(); cin.ignore(10000, '\n');
            }
            values[name] = v;
        }
        cin.ignore(); // xóa newline

        // 3. Gán giá trị vào cây
        assignValues(circuit, values);

        return circuit;
    }
};

int main() {
    MachParser parser;
    MachDien* m = parser.parseAndInput("((R1-R7)+(R2-(R3+R4+R5)))");
    
    cout << "Bieu dien: ";
    m->hienThi();
    cout << endl;
    cout << "Gia Tri: " << m->tinhTongTro() << " Ohm";

    cout << endl;
}