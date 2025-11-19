#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cctype>
#include <cmath>
using namespace std;

// ====================== BIỂU THỨC CƠ SỞ ======================
class Expr {
public:
    virtual double eval(double x) const = 0;
    virtual void print() const = 0;
    virtual ~Expr() = default;
};

// ====================== HẰNG SỐ ======================
class Const : public Expr {
    double val;
public:
    Const(double v) : val(v) {}
    double eval(double) const override { return val; }
    void print() const override { cout << val; }
};

// ====================== BIẾN X ======================
class Var : public Expr {
public:
    double eval(double x) const override { return x; }
    void print() const override { cout << "x"; }
};

// ====================== ĐƠN THỨC (ax^n) ======================
class Term : public Expr {
    double coef;
    int degree;
public:
    Term(double c, int p) : coef(c), degree(p) {}
    double eval(double x) const override { return coef * pow(x, degree); }
    void print() const override {
        if (coef == 0) return;
        if (degree == 0) { cout << coef; return; }
        bool showCoef = (coef != 1 && coef != -1) || degree == 0;
        if (coef == -1 && degree > 0) cout << "-";
        else if (showCoef) cout << coef;
        cout << "x";
        if (degree > 1) cout << "^" << degree;
    }
};

// ====================== PHÉP TOÁN HAI NGÔI ======================
class Binary : public Expr {
protected:
    Expr *left, *right;
    string op;
public:
    Binary(Expr* l, Expr* r, string o) : left(l), right(r), op(o) {}
    void print() const override {
        cout << "("; left->print(); cout << op; right->print(); cout << ")";
    }
    ~Binary() { delete left; delete right; }
};

class Add : public Binary {
public:
    Add(Expr* l, Expr* r) : Binary(l, r, " + ") {}
    double eval(double x) const override { return left->eval(x) + right->eval(x); }
};

class Sub : public Binary {
public:
    Sub(Expr* l, Expr* r) : Binary(l, r, " - ") {}
    double eval(double x) const override { return left->eval(x) - right->eval(x); }
};

class Mul : public Binary {
public:
    Mul(Expr* l, Expr* r) : Binary(l, r, " * ") {}
    double eval(double x) const override { return left->eval(x) * right->eval(x); }
};

// ====================== PARSER VỚI ƯU TIÊN ======================
class ExprParser {
    string s;
    int pos;

    void skip() { while (pos < s.size() && s[pos] == ' ') pos++; }

    Expr* parseAtom() {
        skip();
        if (pos >= s.size()) return nullptr;

        if (s[pos] == '(') {
            pos++;
            Expr* e = parseExpr();
            if (pos < s.size() && s[pos] == ')') pos++;
            return e;
        }

        if (s[pos] == 'x') {
            pos++;
            if (pos < s.size() && s[pos] == '^') {
                pos++;
                int p = 0;
                while (pos < s.size() && isdigit(s[pos])) {
                    p = p * 10 + (s[pos++] - '0');
                }
                return new Term(1.0, p);
            }
            return new Var();
        }

        if (isdigit(s[pos])) {
            double num = 0;
            while (pos < s.size() && isdigit(s[pos])) {
                num = num * 10 + (s[pos++] - '0');
            }
            if (pos < s.size() && s[pos] == 'x') {
                pos++;
                int p = 1;
                if (pos < s.size() && s[pos] == '^') {
                    pos++;
                    p = 0;
                    while (pos < s.size() && isdigit(s[pos])) {
                        p = p * 10 + (s[pos++] - '0');
                    }
                }
                return new Term(num, p);
            }
            return new Const(num);
        }

        return nullptr;
    }

    // Nhân ngầm: )( hoặc sốx
    Expr* parseFactor() {
        Expr* left = parseAtom();
        while (true) {
            skip();
            if (pos >= s.size()) break;
            Expr* right = nullptr;
            if (s[pos] == '(' || isdigit(s[pos]) || s[pos] == 'x') {
                right = parseAtom();
            } else break;
            if (right) left = new Mul(left, right);
            else break;
        }
        return left;
    }

    Expr* parseTerm() {
        Expr* e = parseFactor();
        while (pos < s.size() && (s[pos] == '*' || s[pos] == '/')) {
            char op = s[pos++];
            Expr* right = parseFactor();
            e = new Mul(e, right);
        }
        return e;
    }

    Expr* parseExpr() {
        Expr* e = parseTerm();
        while (pos < s.size() && (s[pos] == '+' || s[pos] == '-')) {
            char op = s[pos++];
            Expr* right = parseTerm();
            if (op == '+') e = new Add(e, right);
            else e = new Sub(e, right);
        }
        return e;
    }

public:
    Expr* parse(const string& str) {
        s = str;
        pos = 0;
        return parseExpr();
    }
};

// ====================== MAIN ======================
int main() {
    string expr = "((3x+5)(4x-6)-(7x+2))(2x^2+3x+1)";
    cout << "Bieu thuc: " << expr << endl;

    ExprParser parser;
    Expr* root = parser.parse(expr);

    if (!root) {
        cout << "Loi phan tich!\n";
        return 1;
    }

    double x = 50;
    cout << "f(" << x << ") = ";
    root->print();
    cout << " = " << root->eval(x) << endl;

    delete root;
    return 0;
}