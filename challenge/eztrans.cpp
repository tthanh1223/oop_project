#include <iostream>
#include <string>
#include <sstream>
#include <bitset>
class Captain{
public:
    Captain();
    std::string encode(std::string time);
};

class Soldier{
private:
    int id;
public:
    Soldier();
    Soldier(int id);
    std::string decode(std::string s);
};

Captain::Captain(){
}
Soldier::Soldier(){

}
Soldier::Soldier(int id){
    this->id = id;
}

std::string hashing(std::string time){
    //hh:mm:ss
    int h,m,s;
    char colon;
    std::stringstream ss(time);
    ss >> h >> colon >> m >> colon >> s;
    unsigned int total = h*3600 + m*60 + s;
    return std::bitset<17>(total).to_string();
}

std::string Captain::encode(std::string time){
    std::string result = hashing(time);
    return result;
}
std::string Soldier::decode(std::string sbinary){
    unsigned int decimal = std::bitset<17>(sbinary).to_ulong();
    int h,m,s;
    h = (int) decimal/3600;
    m = (int) (decimal - h*3600)/60;
    s = decimal - h*3600 - m*60;
    std::string kq;
    std::string hh,mm,ss;
    if (h < 10) hh = "0" + std::to_string(h);
    else hh = std::to_string(h);
    if (m < 10) mm = "0" + std::to_string(m);
    else mm = std::to_string(m);
    if (s < 10) ss = "0" + std::to_string(s);
    else ss = std::to_string(s);

    return hh + ":" + mm + ":" + ss;
}
#include "main.h"
