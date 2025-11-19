#include <vector>
#include <iostream>
#include <iomanip>
using namespace std;


class Node {
protected:
    int value;
public:
    Node() { value = 0;};
    virtual ~Node(){};
    virtual int getValue() = 0;
};

class LeafNode: public Node {
public:
    LeafNode(int k) : Node () { value = k; };
    virtual ~LeafNode() {};
    virtual int getValue() { return value; };
};

class ParentNode: public Node {
private:
    vector<Node*> lst;
public:
    ParentNode(){};
    virtual ~ParentNode(){
        for (Node* child : lst)
        delete child;   
    };
    virtual void addChild(Node* child){
        lst.push_back(child);
    };
    virtual int getValue(){
        int s = 0;
        for (int i = 0; i < lst.size(); i++){
            s += lst[i] -> getValue();
        }
        return s;
    }
    friend ostream& operator<<(ostream &out, const ParentNode &node){
        for (const auto i:node.lst){
            out << i->getValue() << endl;
        }
        return out;
    };

};

int main(){
    LeafNode a1(4);
    LeafNode a2(5);
    ParentNode b;
    b.addChild(&a1);
    b.addChild(&a2);
    cout << b << endl;
    return 0;
}