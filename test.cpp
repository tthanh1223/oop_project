#include<sstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
namespace Utils {
    class String {
    public:
        static vector<string> split(string haystack, string needle) {
            vector<string> result;
            int startPos = 0;
            size_t foundPos = haystack.find(needle, startPos);

            while (foundPos != string::npos) {
                int count = foundPos - startPos;
                string token = haystack.substr(startPos, count);
                result.push_back(token);

                startPos = foundPos + needle.length();
                foundPos = haystack.find(needle, startPos);
            }

            // The remaining
            string token = haystack.substr(startPos, haystack.length() - startPos);
            result.push_back(token);

            return result;
        }
    };
}
int main(){
    std::string a("w=12, h=12");
    vector<string> tokens = Utils::String::split(a, ", ");
    int w, h;
    for (auto& str: tokens){
        int idx = str.find("=");
        w = stoi(str.substr(idx+1));
        cout << w << endl;
    }
    return 0;
}