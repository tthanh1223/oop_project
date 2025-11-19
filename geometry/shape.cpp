#ifndef _HEIGHT_FIGURE_H
#define _HEIGHT_FIGURE_H

//-----------HeightFigure-------------//
class HeightFigure {
protected:
    int mWidth;
    int mHeight;
public:
    HeightFigure();
    HeightFigure(int, int);
    virtual ~HeightFigure();
    virtual float Area() = 0;
    int getWidth() const { return mWidth; }
    int getHeight() const { return mHeight; }
};

HeightFigure::HeightFigure(){
    mWidth = 0;
    mHeight = 0;
};
HeightFigure::HeightFigure(int w, int h){
    mWidth = w;
    mHeight = h;
};
HeightFigure::~HeightFigure(){};
#endif
//--------------Rectangle----------------//
class Rectangle: public HeightFigure{
public:
    Rectangle();
    Rectangle(int, int);
    virtual ~Rectangle();
    virtual float Area();
};
Rectangle::Rectangle() : HeightFigure(){}
Rectangle::Rectangle(int h ,int w): HeightFigure(h, w){}
Rectangle::~Rectangle(){
}
float Rectangle::Area(){
    return mWidth*mHeight;
}

//--------------Triangle----------------//
class Triangle: public HeightFigure {
public:
    Triangle();
    Triangle(int, int);
    virtual ~Triangle();
    virtual float Area();
};

Triangle::Triangle() : HeightFigure(){};
Triangle::Triangle(int h, int w): HeightFigure(h,w){};
Triangle::~Triangle(){};
float Triangle::Area(){
    return mWidth*mHeight/2;
}
//--------------Square----------------//
class Square: public Rectangle {
public:
    Square();
    Square(int);
    virtual ~Square();
    virtual float Area();
};

Square::Square() : Rectangle() {};
Square::Square(int a): Rectangle(a,a){};
Square::~Square(){};
float Square::Area(){ return mWidth*mWidth;};

#include <iostream>
#include <fstream>
#include <string>
#include <list>
using namespace std;
class FigureList {
protected:
    list<HeightFigure*> mList;
    int mFigureCount;
public:
    FigureList();
    virtual ~FigureList();
    void ReadFigureListFromFile(std::string filename);
    void ReadFigureListFromKeyboard();
    void WriteFigureListToFile();
    float CalculateTotalArea();
};

FigureList::FigureList(){
    mList = {};
}

FigureList::~FigureList(){
    for (auto f : mList)
        delete f;
    mList.clear();
}

void FigureList::ReadFigureListFromFile(std::string filename){
    std::ifstream in_file(filename);
    if (!in_file.is_open()) {
        cerr << "Cannot open file: " << filename << endl;
        return;
    }
    int num_figures;
    in_file >> num_figures;
    mFigureCount = num_figures;

    for (int i = 0; i < num_figures; i++){
        string type;
        int h, w;
        in_file >> type;
        if (type == "RECT"){
            in_file >> w >> h;
            mList.push_back(new Rectangle(w, h));
        } else if (type == "TRI"){
            in_file >> w >> h;
            mList.push_back(new Triangle(w,h));
        } else if (type == "SQR"){
            in_file >> w;
            mList.push_back(new Square(w));
        }
    }
    in_file.close();
}

void FigureList::ReadFigureListFromKeyboard() {
    cout << "Nhap so luong hinh: ";
    cin >> mFigureCount;

    for (int i = 0; i < mFigureCount; i++) {
        cout << "\nChon loai hinh #" << i + 1 << ":\n";
        cout << "1. Hinh chu nhat\n";
        cout << "2. Hinh tam giac\n";
        cout << "3. Hinh vuong\n";
        cout << "Lua chon: ";

        int choice;
        cin >> choice;

        HeightFigure* fig = nullptr;
        int w, h, a;

        switch (choice) {
        case 1:
            cout << "Nhap chieu rong va chieu cao: ";
            cin >> w >> h;
            fig = new Rectangle(w, h);
            break;
        case 2:
            cout << "Nhap chieu rong va chieu cao: ";
            cin >> w >> h;
            fig = new Triangle(w, h);
            break;
        case 3:
            cout << "Nhap canh hinh vuong: ";
            cin >> a;
            fig = new Square(a);
            break;
        default:
            cout << "Lua chon khong hop le. Bo qua.\n";
            i--; // để lặp lại lượt nhập này
            continue;
        }

        mList.push_back(fig);
    }
}

void FigureList::WriteFigureListToFile() {
    ofstream out_file("output.txt");
    if (!out_file.is_open()) {
        cerr << "Khong the mo file de ghi!" << endl;
        return;
    }

    // Ghi số lượng hình
    out_file << mFigureCount << endl;

    // Ghi từng hình theo định dạng đọc được
    for (auto f : mList) {
        if (dynamic_cast<Rectangle*>(f) && !dynamic_cast<Square*>(f)) {
            out_file << "RECT " << f->getWidth() << " " << f->getHeight()<< endl;
        }
        else if (dynamic_cast<Triangle*>(f)) {
            out_file << "TRI " << f->getWidth() << " " << f->getHeight() << endl;
        }
        else if (dynamic_cast<Square*>(f)) {
            out_file << "SQR " << f->getWidth() << endl;
        }
    }

    out_file.close();
    cout << "Da ghi danh sach vao file output.txt thanh cong!\n";
}


float FigureList::CalculateTotalArea(){
    float total_area = 0;
    list<HeightFigure*> ::iterator it;
    for (it = mList.begin(); it != mList.end(); it++)
        total_area += (*it)->Area();
    return total_area;
}
int main() {
    FigureList fl; // tạo danh sách hình
    int choice;
    while (true) {
        cout << "\n==============================\n";
        cout << " CHUONG TRINH QUAN LY HINH HOC\n";
        cout << "==============================\n";
        cout << "1. Doc danh sach hinh tu file\n";
        cout << "2. Nhap danh sach hinh tu ban phim\n";
        cout << "3. Ghi danh sach hien tai ra file\n";
        cout << "4. Tinh tong dien tich tat ca cac hinh\n";
        cout << "0. Thoat\n";
        cout << "Lua chon: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string filename;
            cout << "Nhap ten file (vd: input.txt): ";
            cin >> filename;
            fl.ReadFigureListFromFile(filename);
            cout << "=> Doc file thanh cong!\n";
            break;
        }
        case 2:
            fl.ReadFigureListFromKeyboard();
            cout << "=> Da nhap xong danh sach tu ban phim!\n";
            break;

        case 3:
            fl.WriteFigureListToFile();
            break;

        case 4: {
            float total = fl.CalculateTotalArea();
            cout << "Tong dien tich tat ca cac hinh: " << total << endl;
            break;
        }

        case 0:
            cout << "Tam biet!\n";
            return 0;

        default:
            cout << "Lua chon khong hop le, vui long thu lai.\n";
            break;
        }
    }

    return 0;
}