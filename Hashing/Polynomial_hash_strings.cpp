#include <iostream>
#include <string>
using namespace std;

struct Node {
    int val;
    Node* next;

    Node(int v) {
        val = v;
        next = nullptr;
    }
};

class StringKeyHashMap {
private:
    int m;
    int p;
    Node** table;

int hashFunc(const string& key) const {
        long long hashVal = 0;
        for (int i = 0; i < (int)key.length(); i++) {
            unsigned char ch = (unsigned char)key[i];
            hashVal = (hashVal * p + ch) % m;
        }
        return (int)(hashVal % m);
    }

public:
    StringKeyHashMap(int size = 13, int base = 31) {
        m = size;
        p = base;
        table = new Node*[m];
        for (int i = 0; i < m; i++) {
            table[i] = nullptr;
        }
    }

void insert(const string& key, int val) {
        int idx = hashFunc(key);
        Node* newNode = new Node(val);
        newNode->next = table[idx];
        table[idx] = newNode;
    }

bool search(const string& key) const {
        int idx = hashFunc(key);
        Node* curr = table[idx];
        if (curr == nullptr) {
            return false;
        }
        cout << "Index " << idx << " values: ";
        while (curr != nullptr) {
            cout << curr->val << " ";
            curr = curr->next;
        }
        cout << "\n";
        return true;
    }

bool remove(const string& key) {
        int idx = hashFunc(key);
        if (table[idx] == nullptr) {
            return false;
        }
        Node* temp = table[idx];
        table[idx] = table[idx]->next;
        delete temp;
        return true;
    }

void display() const {
        for (int i = 0; i < m; i++) {
            cout << "Index " << i << ": ";
            Node* curr = table[i];
            while (curr != nullptr) {
                cout << curr->val << " -> ";
                curr = curr->next;
            }
            cout << "NULL\n";
        }
    }

~StringKeyHashMap() {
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
};

int main() {
    StringKeyHashMap hm(7, 31);

    hm.insert("cat", 10);
    hm.insert("act", 20); 
    hm.insert("dog", 30);

    hm.display();
    hm.search("cat");
    hm.remove("cat");
    cout << "After remove "<<"\n";
    hm.display();

    return 0;
}