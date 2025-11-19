#include <iostream>
#include <string>
#include <bitset>
#include <sstream>
#include <cmath>
#include <algorithm>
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

Captain::Captain(){}
Soldier::Soldier(){}
Soldier::Soldier(int id){
    this->id = id;
}

std::string hashing(std::string time){
    int h, m, s;
    char colon;
    std::stringstream ss(time);
    ss >> h >> colon >> m >> colon >> s;
    int seconds = h*3600 + m*60 + s;
    std::bitset<17> sbinary(seconds);
    std::bitset<22> sendbinary;
    int index = 0;
    for (int i = 1; i <= 22; i++){
        if (i == 1 || i == 2 || i == 4 || i == 8 || i == 16) continue;
        sendbinary[i-1] = sbinary[index];
        index++;
    }

    for (int j = 0; j < 5; j++){
        int parity_pos = 1 << j;
        int count = 0;
        for (int i = 1; i <= 22; i++){
            if (i & parity_pos) {
                if (sendbinary[i-1]) count++;
            }
        }
        sendbinary[parity_pos-1] = count % 2;
    }
    return sendbinary.to_string();
}

std::string Captain::encode(std::string time){
    std::string sb = hashing(time);
    return sb;
}

std::string Soldier::decode(std::string s){
    std::string error_bit = "";
    for (int j = 0; j < 5; j++){
        int parity_pos = 1 << j;
        int count = 0;
        for (int i = 0; i <= 21; i++){
            if ((i+1) & parity_pos){
                if (s[21-i] == '1') count++;
            }
        }
        error_bit += std::to_string(count % 2);
    }
    std::reverse(error_bit.begin(),error_bit.end());
    std::bitset<5> error_mess(error_bit);
    int wrong_index = (int)error_mess.to_ulong(); 


    if (wrong_index > 0 && wrong_index <= 22) {
        s[22 - wrong_index] = (s[22 - wrong_index] == '0') ? '1' : '0';
    }

    std::string data_bits = "";
    for (int i = 1; i <= 22; i++) {
        if (i != 1 && i != 2 && i != 4 && i != 8 && i != 16)
            data_bits += s[22 - i];
    }

    std::reverse(data_bits.begin(),data_bits.end());
    unsigned int decimal = std::bitset<17>(data_bits).to_ulong();
    int h,m,sec;
    h = (int) decimal/3600;
    m = (int) (decimal - h*3600)/60;
    sec = decimal - h*3600 - m*60;
    std::string kq;
    std::string hh,mm,ss;
    if (h < 10) hh = "0" + std::to_string(h);
    else hh = std::to_string(h);
    if (m < 10) mm = "0" + std::to_string(m);
    else mm = std::to_string(m);
    if (sec < 10) ss = "0" + std::to_string(sec);
    else ss = std::to_string(sec);
    return hh + ":" + mm + ":" + ss;
}
int main() {
    Captain captain;
    Soldier soldier(1);

    std::string original_time = "13:45:59";
    std::cout << "Original Time: " << original_time << std::endl;

    // Mã hóa
    std::string encoded_message = captain.encode(original_time);
    std::cout << "Encoded (22 bits): " << encoded_message << std::endl;

    // Giả lập không có lỗi
    std::string decoded_time_no_error = soldier.decode(encoded_message);
    std::cout << "Decoded (no error): " << decoded_time_no_error << std::endl;

    // Giả lập có 1 bit lỗi (ví dụ: lật bit ở vị trí thứ 7)
    std::string corrupted_message = encoded_message;
    corrupted_message[6] = (corrupted_message[6] == '0' ? '1' : '0');
    std::cout << "Corrupted Message: " << corrupted_message << std::endl;

    // Giải mã thông điệp bị lỗi
    std::string decoded_time_with_error = soldier.decode(corrupted_message);
    std::cout << "Decoded (1-bit error corrected): " << decoded_time_with_error << std::endl;

    return 0;
}
/*
0 1 0 1 0 1    1 1 0 0 1 0 0    1 1 1    0
0 1 0 1 0 1 p5 1 1 0 0 1 0 0 p4 1 1 1 p3 0 p2 p1
even = 0 
odd  = 1
p1 = 7 -> 1
p2 = 6 -> 0
p3 = 6 -> 0
p4 = 3 -> 1
p5 = 3 -> 1

22 21 20 19 18 17 p5 15 14 13 12 11 10 9 p4 7 6 5 p3 3 p2 p1
 0  1  0  1  0  1  1  1  1  0  0  1  0 0  1 1 1 1  0 0  0  1 
 0  1  0  1  0  1  1  1  1  0  0  0  0 0  1 1 1 1  0 0  0  1
p1 = 7 = 1
p2 = 5 = 1
p3 = 6 = 0
p4 = 3 = 1
p5 = 4 = 0
01011: 11 
*/