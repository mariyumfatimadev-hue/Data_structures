#include<iostream>
using namespace std;

class BookNode {
public:
int bookID; // Book's unique ID (must be unique)
string title; // Book's title
string author; // Book's author
double price; // Book's price (Rs.)
BookNode* left; // Pointer to the left subtree of a node
BookNode* right; // Pointer to the right subtree of a node
BookNode(int v){
	bookID = v;
	title = nullptr;
	author = nullptr;
	price = 0.0;
	left = nullptr;
	right =  nullptr;
	
}
BookNode(int id, string titl, string auth, double p){
	bookID = id;
	title = titl;
	author = auth;
	price = p;
	left = nullptr;
	right = nullptr;
 }
};


class LibraryBST {
private:
BookNode* root; 
// Pointer to the root node of the tree
void destroy (BookNode* b){
	if(!b)
     return;
    destroy(b->left);
    destroy(b->right);
    delete b;
}
BookNode* getParentNode(BookNode* curr, BookNode* target) const {
        if (curr == nullptr || curr == target) 
         return nullptr;
        if (curr->left == target || curr->right == target)
          return curr;
        
        BookNode* leftResult = getParentNode(curr->left, target);
        if (leftResult != nullptr) 
         return leftResult;
        
        return getParentNode(curr->right, target);
}
public:
LibraryBST(){ // Default constructor
 root = nullptr;
}
LibraryBST(BookNode*bst ){
	root = bst;
	
}
// BookNode* getParent(int id)  {
//        BookNode* target = findNode(root, id);
//        if (target == nullptr || target == root) {
//            cout << "Parent does not exist!" << endl;
//            //return ;
//        }
//        BookNode*pNode = getParentNode(root, target);
//        return (pNode != nullptr)  
//		pNode->bookID : BookNode();
//    }
//BookNode*searchkey(int key){
//    if(!root){
//        return nullptr;
//    }
//    BookNode* curr = root;
//    while(curr != nullptr){
//        if(curr->bookID == key){
//            return curr;
//        }
//        if(curr->bookID> key){
//            curr = curr->left;
//        }
//        else{
//            curr = curr->right;
//        }
//
//    }
//    return curr;
//    
//}
void insert(int key){
        if(!root)
          root = new BookNode(key);
        BookNode*curr = root;
        BookNode*p;
        while(curr!= nullptr){
            if(curr->bookID >key){
                p = curr;
                curr = curr->left;
            }
            else{
                p = curr;
                curr = curr->right;
            }
            if(p->bookID>key){
                p->left = new BookNode(key);
            }
            else{
                 p->right = new BookNode(key);
            }
        }
    }
    
BookNode*findNode(BookNode*r, int v){
    if(!r){
        return nullptr;
    }
    if(r->bookID == v){
        return r;
    }
    BookNode*l =findNode(r->left,v);
    if(l){
        return l;
    } 
    return findNode(r->right,v);
}

bool addBook (int id, string tit , string auth, double p){
 bool exsits = findNode(root, id);
 if(exsits)
   return false;
 else{
 
    root = new BookNode(id);
	BookNode*curr = root;
	if(curr->left == nullptr || curr->right == nullptr ){
     insert(id);
	return true;
	}
}
}
//	
//void display(int id){
//	if(bookID != id){
//	 cout<<"id does exsist";
//	 	
//	}
//	else
//	 {
//	 	
//	 }
//}

//bool findBook(int id ){
//	bool search = searchkey(id);
//	if(search){
//		display(id);
//	}
//	
//}
//bool removeBook (int id){
//
//    if(root == nullptr)
//     return;
//    BookNode* curr = root;
//    BookNode*p;
//        while(curr!= nullptr && curr->data != key){
//            p = curr;
//            if(curr->id>key){
//             curr = curr->left;
//            }
//            else{
//                curr = curr->right;
//            }
//            if (curr == nullptr) {
//        cout << "Node not found!" << endl;
//        return;
//    }
//    if (curr->left == nullptr && curr->right == nullptr) {
//        if (p == nullptr) {
//            root = nullptr; 
//        } 
//        else if (p->left == curr) {
//            p->left = nullptr;
//        } 
//        else {
//            p->right = nullptr;
//        }
//        delete curr;
//    }
//            if(curr->left && !curr->right || !curr->left && curr->right){
//              Node<T> * Parent = getParent(key);
//              if(!curr->left && curr->right){
//                parent->right = curr->right;
//                delete curr;
//              }
//              if(curr->left && !curr->right){
//                parent->left = curr->left;
//                delete curr;
//              } 
//            }
//}
//}
//~LibraryBST (){
//	BookNode *v = root;
//    destroy(v);
//}
//void showCatalog ();

};
int main(){
LibraryBST bst;
bst.insert(100);
bst.insert(95);
bst.insert(92);
bst.insert(98);
bst.insert(110);
bst.insert(109);
bst.insert(111);
 
int id;
string author_name, book_title;
double price;
cout<<"enter book id";
cout<<"enter author name";
cout<<"enter book title";
cout<<"enter price of book";
cin>>id;
cin>>author_name;
cin>>book_title;
cin>>price;
cout<<" 1- Add a new book 2-Find a book 3- View complete catalog 4- quit";
int choice;
cout<<"enter your choice 1,2,3,4";
if (choice ==1){
	 bool added = bst.addBook(id, book_title,author_name, price);
	 if(added)
	  cout<<"book is added";
	  else
	   cout<<"already exsist";
}
}