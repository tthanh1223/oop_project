#include <iostream>
#include <string>
using namespace std;

class Logger {
private:
    Logger() {}; //ẩn hàm khởi tạo
    Logger(const Logger&) = delete; //khởi tạo có biến ẩn luôn
    Logger& operator=(const Logger&) = delete; //khởi tạo gán ẩn luôn
public:
    static Logger& getInstance(){
        static Logger instance; //tạo 1 lần duy nhất
        return instance;
    }

    void log(const string& message) {
        cout << "[LOG]" << message << endl;
    }
};

int main() {
    Logger& a = Logger::getInstance();
    Logger& b = Logger::getInstance();

    a.log("Hello");
    b.log("This is singleton");

    cout << "Same instance? " << (&a == &b ? "Yes" : "No") << endl;
}