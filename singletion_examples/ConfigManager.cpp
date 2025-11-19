#include <iostream>
#include <string>
#include <unordered_map>
#include <mutex>
#include <thread>
using namespace std;

class ConfigManager {
private:
    unordered_map<string, string> configs;
    static ConfigManager* instance;
    static mutex mtx;

    ConfigManager() {}  // private constructor

public:
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

    static ConfigManager* getInstance() {
        if (instance == nullptr) {
            lock_guard<mutex> lock(mtx);  // chỉ 1 thread được vào
            if (instance == nullptr) {
                instance = new ConfigManager();
            }
        }
        return instance;
    }

    void setConfig(const string& key, const string& value) {
        lock_guard<mutex> lock(mtx);
        configs[key] = value;
    }

    string getConfig(const string& key) {
        lock_guard<mutex> lock(mtx);
        return configs.count(key) ? configs[key] : "(null)";
    }
};

// Khởi tạo static member
ConfigManager* ConfigManager::instance = nullptr;
mutex ConfigManager::mtx;

// Test đa luồng
void worker(int id) {
    ConfigManager* cfg = ConfigManager::getInstance();
    cfg->setConfig("thread_" + to_string(id), "ok");
    cout << "Thread " << id << " dung instance co đia chi " << cfg << endl;co
}

int main() {
    thread t1(worker, 1);
    thread t2(worker, 2);
    thread t3(worker, 3);

    t1.join();
    t2.join();
    t3.join();

    ConfigManager* c = ConfigManager::getInstance();
    cout << "Config thread_1 = " << c->getConfig("thread_1") << endl;
}
