#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdio>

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

std::string toBinary(int n, int len){
    std::string binary(len, '0');
    int i = len - 1;
    while (n > 0 && i >= 0){
        binary[i] = (n % 2 == 0 ? '0' : '1');
        n /= 2;
        i--;
    }
    return binary;
}

std::string hashing(std::string time){
    //hh:mm:ss
    int h,m,s;
    sscanf(time.c_str(), "%d:%d:%d", &h, &m, &s);
    int seconds = h*3600 + m*60 + s;
    std::string data_bits = toBinary(seconds, 17);
    std::string encoded_str(22, ' ');
    int index = 0;
    for (int i = 1; i <= 22; i++){
        if (ceil(log2(i)) == floor(log2(i))) { continue; }
        encoded_str[i-1] = data_bits[index++];
    }

    for (int j = 0; j < 5; j++){
        int parity_pos = 1 << j;
        int count = 0;
        for (int i = 1; i <= 22; i++){
            if (i == parity_pos) continue;
            if ((i & parity_pos) && (encoded_str[j - 1] == '1')){ count++; }
        }
        encoded_str[parity_pos - 1] = (count % 2 == 0) ? '0' : '1';
    }
    return encoded_str;
}

std::string Captain::encode(std::string time){
    std::string result = hashing(time);
    return result;
}

int toDecimal(const std::string& bin) {
        return std::stoi(bin, nullptr, 2);
}

std::string Soldier::decode(std::string s){
    int error_pos = 0;
    for (int i = 0; i < 5; i++){
        int parity_pos = 1 << i;
        int count = 0;
        for (int j = 1; j <= 22; j++){
            if ((j & parity_pos) && (s[j - 1] == '1')){
                    count++;
                }
            }
        if (count % 2 != 0) error_pos += parity_pos;
    }

    if (error_pos != 0 ){
        s[error_pos - 1] = (s[error_pos - 1] == '0' ? '1' : '0');
    }
    
    std::string data_bits = "";
    for (int i = 1; i <= 22; i++){
        if (ceil(log2(i)) != floor(log2(i))){
            data_bits += s[i - 1];
        }
    }

    int decimal = toDecimal(data_bits);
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