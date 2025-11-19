#include <iostream>
#include <string>
using namespace std;

class DatabaseConnection {
private:
    bool connected = false;
    DatabaseConnection() {};
    DatabaseConnection(const DatabaseConnection&) = delete;
    DatabaseConnection& operator=(const DatabaseConnection&) = delete;
public:
    static DatabaseConnection& getInstance() {
        static DatabaseConnection instance;
        return instance;
    }

    void connect() {
        if (!connected) {
            cout << "Connecting to database..." << endl;
            connected = true;
        }
    }

    void disconnect() {
        if (connected) {
            cout << "Disconnected." << endl;
            connected = false;
        }
    }

    void query(const string& sql) {
        if (connected)
            cout << "Querying: " << sql << endl;
        else   
            cout << "Not connected!" << endl;
    }
};
int main() {
    DatabaseConnection& db1 = DatabaseConnection::getInstance();
    DatabaseConnection& db2 = DatabaseConnection::getInstance();

    db1.connect();
    db1.query("SELECT * FROM users");
    db2.query("DELETE FROM products");
    db2.disconnect();

    cout << "Same instance? " << (&db1 == &db2 ? "Yes" : "No") << endl;
}

