#include <iostream>
#include <vector>
#include <algorithm>

// n lẻ: A lấy B lấy -> n = 1: A lấy A win
// xử lí trường hợp n chẵn: 2^m.r với r lẻ thì lấy sau
// nếu B lấy 1 số lẻ thì mình sẽ thắng -> vì mình ở trạng thái thắng
// nếu B lấy 1 số chẵn:  k = 2^q.x với q <= m.
// ta thấy B sẽ lấy 1 số chẵn phải nhỏ hơn 2^(m-1).r
// nếu r = 1 thì mình thua chặt
int divided_pow_2(int k){
    int s = 0;
    int d = 1;
    while (k % 2 == 0){
        s += 1;
        k /= 2;
        d *= 2;
    }
    return d;
}

bool is_pow_2(int n){
    int s = 1;
    while (s < n){
        s *= 2;
    }
    return s == n;
}

class Player {
private:
    int n_total;
    int k_max_allowed;
public:
    Player(){
        n_total = 0;
        k_max_allowed = 0;
    };
    
    Player(int n){
        n_total = n;
        k_max_allowed = n - 1;
    };
    
    bool goFirst(){
        if (n_total == 1) return false;
        return (n_total % 2 == 1 || (!is_pow_2(n_total) && (n_total % 2 == 0)));
    };

    int play(){
        if (k_max_allowed >= n_total){
            n_total = 0;
            return n_total;
        }      
        int move =std::min(divided_pow_2(n_total), k_max_allowed);
        
        return move;
    };
    void playBack(int k){
        if (k > 0 && k <= n_total)  
            n_total -= k;
        k_max_allowed = k;
    };
};


#include "main.h"
