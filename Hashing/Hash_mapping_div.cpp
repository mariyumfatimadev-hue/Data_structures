#include<iostream>
#include<string>
using namespace std;
struct Node{
    int value;
    Node* next;
    Node(int v){
         value = v;
        next = nullptr;
    }
};
class Hashing{
private: 
 int m; //which is size of hash map
 Node**table;
 int Hashfunction(int value, int m){
    int rem = value%m;
    if(rem<0){
        rem = rem + m;
    }
    return rem;
 }
int mutiplication_hash_fuction(int key, int m){
if(key<0){
      key = ((key % m) + m) % m;
}
double A = 0.6180339887;
double prod = key * A;
double frac = prod - (int)prod;
int index = (int)(m * frac);
return index;
}

public:
 Hashing(int size) {
        m = size;
        table = new Node*[m];
        for (int i = 0; i < m; i++) {
            table[i] = nullptr;
        }
    }
void insert(int value){
int index = Hashfunction(value, m);
Node* curr = table[index];
while(curr!= nullptr){
    if(curr->value == value){
        return;
    }
    curr = curr->next;
}

Node*newnode = new Node(value);
newnode ->next = table[index];
table[index] = newnode;
}
bool search(int value){
int index = Hashfunction(value, m);
Node* curr = table[index];
while (curr != nullptr) {
    if (curr->value == value) {
            return true;
    }
    curr = curr->next;
   }
return false;
    }

bool remove(int val) {
int idx = Hashfunction(val,m);
    Node* curr = table[idx];
    Node* prev = nullptr;
 while (curr != nullptr) {
    if (curr->value == val) {
        if (prev == nullptr) {
            table[idx] = curr->next;
        } else {
            prev->next = curr->next;
        }
delete curr;
    return true;
}
prev = curr;
curr = curr->next;
}
    return false;
}
~Hashing() {
for (int i = 0; i < m; i++) {
    Node* curr = table[i];
        while (curr != nullptr) {
                Node* temp = curr;
                curr = curr->next;
                delete temp;
        }
    }
    delete[] table;
}
void display(){
for (int i = 0; i < m; i++) {
cout << "Index " << i << ": ";
Node* curr = table[i];
while (curr != nullptr) {
    cout << curr->value << " -> ";
    curr = curr->next;
}
cout << "NULL\n";
        }
}
};
int main(){
    Hashing h(13);
    h.insert(12);
    h.insert(22);
    h.insert(23);
    h.insert(28);
    h.insert(24);
    //h.search(24);
    h.display();
    h.remove(28);
    cout<<"After\n";
     h.display();
}