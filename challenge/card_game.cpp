#include <string>
#include <map>
#include <algorithm>
#include <vector>
using namespace std;

vector<string> RANKS = {"2","3","4","5","6","7","8","9","10","J","Q","K","A"};
vector<char> SUITS = {'P', 'T', 'C', 'H'};

class An {
public:
    An();
    vector<string> pick(vector<string> X);
};

class Binh {
public:
    Binh();
    string guess(vector<string> Y);
};

int get_rank_index(string card){
    string rank = card.substr(0, card.size() - 1);
    for (int i = 0; i < 13; i++)
        if (RANKS[i] == rank) return i;
    return -1;
}

char get_suit(string card){
    return card.back();
}

bool card_compare(string a, string b){
    char suit_a = get_suit(a);
    char suit_b = get_suit(b);
    if (suit_a != suit_b) return suit_a < suit_b;
    return get_rank_index(a) < get_rank_index(b);
}

An::An(){}

vector<string> An::pick(vector<string> X){
    map<char, vector<string>> cards_by_suit;
    for (auto &card: X){
        cards_by_suit[get_suit(card)].push_back(card);
    }
    
    char chosen_suit;
    for (auto &p: cards_by_suit){
        if (p.second.size() >= 2) {
            chosen_suit = p.first;
            break;
        }
    }
    
    vector<string> same_suit = cards_by_suit[chosen_suit];
    string card1 = same_suit[0];
    string card2 = same_suit[1];
    
    int r1 = get_rank_index(card1);
    int r2 = get_rank_index(card2);
    
    int dis = (r2 - r1 + 13) % 13;
    
    string shown, hidden;
    int offset;
    
    if (dis >= 1 && dis <= 6){
        shown = card1;
        hidden = card2;
        offset = dis;
    }
    else {
        shown = card2;
        hidden = card1;
        offset = (r1 - r2 + 13) % 13;
    }
    
    vector<string> rest_cards;
    for (auto &c: X){
        if (c != shown && c != hidden)
            rest_cards.push_back(c);
    }
    
    sort(rest_cards.begin(), rest_cards.end(), card_compare);
    
    vector<vector<int>> permutations;
    vector<int> p = {0,1,2,3};
    int count = 0;
    do {
        permutations.push_back(p);
        count++;
        if (count == 6) break;
    }
    while (next_permutation(p.begin(), p.end()));
    
    vector<string> ordered(4);
    for (int i = 0; i < 4; i++)
        ordered[i] = rest_cards[permutations[offset - 1][i]];
    
    vector<string> result = {shown};
    result.insert(result.end(), ordered.begin(), ordered.end());
    
    return result;
}

Binh::Binh(){}

string Binh::guess(vector<string> Y){
    string first_card = Y[0];
    char suit = get_suit(first_card);
    int r_shown = get_rank_index(first_card);
    
    vector<string> rest(Y.begin() + 1, Y.end());
    
    vector<string> sorted_rest = rest;
    sort(sorted_rest.begin(), sorted_rest.end(), card_compare);
    
    vector<vector<int>> permutations;
    vector<int> p = {0,1,2,3};
    int count = 0;
    do {
        permutations.push_back(p);
        count++;
        if (count == 6) break;
    }
    while (next_permutation(p.begin(), p.end()));
    
    int offset = 0;
    for (int i = 0; i < 6; i++){
        vector<string> check(4);
        for (int j = 0; j < 4; j++)
            check[j] = sorted_rest[permutations[i][j]];
        
        if (check == rest){
            offset = i + 1;
            break;
        }
    }
    
    int r_hidden = (r_shown + offset) % 13;
    string hidden = RANKS[r_hidden] + string(1, suit);
    
    return hidden;
}
#include "main.h"