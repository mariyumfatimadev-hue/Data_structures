#include "NODE.H"
#include<iostream>
#include<string>
using namespace std;

template <class T>
class Linkedlist{
	
private:
		Node<T>* head;
public:
		Linkedlist(){
			head = nullptr;
		}
		
		
void insertathead(T v){ 
		if(head == nullptr){
			head = new Node<T>(v);
			return;
		}
		
			Node<T>*temp = new Node<T>(v);
			temp->next = head;
			head = temp;
		}
		
		
void insertattail(T v){
		if(head == nullptr){
			head = new Node<T>(v);
			return;
		}
		Node<T>*temp = head;
		while(temp->next != nullptr){
			temp = temp->next;
			
		}
		temp->next = new Node<T>(v);
	}
	
void removeathead(){
		if(head == nullptr){
			return;
		}
     Node<T>*temp = head;
	 head = head->next;
	 delete temp;	
	}
	
	
	
void removeattail(){
		if(head == nullptr){
			return;
		}
		if(head->next == nullptr){
			delete head;
			head = nullptr;
			return;
		}
		
		Node<T>*temp = head;
		while(temp->next->next != nullptr){
		  temp = temp->next;
		  
		}
		delete temp->next;
	    temp->next = nullptr;
	}
	

	
bool search (T key){
	Node<T>*temp = head;
		while(temp !=nullptr){
			if(temp->info ==key){
				return true;
			
			}
		temp = temp->next;	
		}
		return false;
	}
	
void remove(T key){
    if(head == nullptr)
	  return;
	  
    if(head->info == key){
        Node<T>* temp = head;
        head = head->next;
        delete temp;
        return;
    }
    Node<T>* previous = head;
    Node<T>* temp = head->next;
    while(temp != nullptr && temp->info != key){
        previous = temp;
        temp = temp->next;
    }
    if(temp == nullptr) return;
    previous->next = temp->next;
    delete temp;
}
		
void insertafterkey(T v, T key){
		Node<T>*temp = head;
		while(temp != nullptr && temp->info != key){
		
			temp = temp->next;
	}
	  if(temp == nullptr)
	    return;
  Node<T>* newnode = new Node<T>(v);
  newnode->next = temp->next;
  temp->next = newnode;
	}


void removeafterkey( T key){
    if (head == nullptr) 
     return;
	Node<T> *temp = head;
 while(temp != nullptr && temp->info != key){
		temp = temp->next;
	}
if(temp == nullptr || temp->next == nullptr){
        return;                        
    }
Node<T> * del = temp->next;
temp->next = del->next;
delete del;

	
}
	
void insertbeforekey(T v, T key){
		if(head == nullptr){
			return;
		}
		if(head ->info ==key){
			Node<T>*newnode = new Node<T>(v);
			newnode->next = head;
			head = newnode;
			return;
		}
		Node<T>*temp = head;
		while(temp != nullptr && temp->next->info != key){
		
			temp = temp->next;
		
	}
	if (temp->next == nullptr) 
	  return;
	Node<T>* newnode = new Node<T>(v);
		newnode->next = temp->next;
		temp->next = newnode;
	}

void removebeforekey(T key) {
        if (head == nullptr || head->next == nullptr) return;
        if (head->info == key) return;       
        if (head->next->info == key) {        
            removeathead();
            return;
        }
        Node<T>* temp = head;                 
        while (temp->next->next != nullptr && temp->next->next->info != key) {
            temp = temp->next;
        }
        if (temp->next->next == nullptr) return;   
        Node<T>* del = temp->next;
        temp->next = del->next;
        delete del;
    }
	



void display(){
    Node<T>* temp = head;
    while(temp != nullptr){
        cout << temp->info;
        temp = temp->next;
    }
}


int countNodes(){
    int count = 0;
    Node<T>* temp = head;
    while(temp != nullptr){
        count++;
        temp = temp->next;
    }
    return count;
}


bool update(T oldVal, T newVal){
    Node<T>* temp = head;
    while(temp != nullptr && temp->info != oldVal){
        temp = temp->next;
    }
    if(temp == nullptr){
        return false;                   
    }
    temp->info = newVal;
    return true;
}


Linkedlist(const Linkedlist<T>& other){
    head = nullptr;
    if(other.head == nullptr){
        return;                         
    }
    head = new Node<T>(other.head->info);   
    Node<T>* cur = head;                    
    Node<T>* o = other.head->next;          

    while(o != nullptr){
        cur->next = new Node<T>(o->info);   
        cur = cur->next;
        o = o->next;
    }
}
Linkedlist<T>& operator=(const Linkedlist<T>& other) {
    if (this == &other) 
	 return *this;  
    while (head != nullptr) 
	  removeathead();   
    if (other.head == nullptr) 
	 return *this;
    head = new Node<T>(other.head->info);
    Node<T>* cur = head;
    Node<T>* o = other.head->next;
    while (o != nullptr) {
        cur->next = new Node<T>(o->info);
        cur = cur->next;
        o = o->next;
    }
    return *this;
}
~Linkedlist(){
	
	while(head!=nullptr){
	Node<T> *temp = head ->next;
	delete head;
 head = temp;
}
}


//move kth node
bool moveKthNodeToFront(int k){
	if(k <1){
		return false;
	}
	if(head == nullptr){
		return false;
	}
	Node<T>*curr = head;
	Node<T>*prev = nullptr;
	int count = 1;
	while(curr->next != nullptr && count< k){
		prev= curr;
		curr = curr->next;
		count++;
		if(k>count){
			return false;
		}
	}
prev->next = curr->next;
curr->next = head;
head = curr;
return true;
}

//task 2
void split(Linkedlist& list1, Linkedlist& list2){
Node<T>*temp = head;
int k =0;
while(temp->next != nullptr && k<7)	{
	if(k%2 != 0){
		list1.head  = temp->next;
		temp = temp->next;  
	}
	else
	list2.head = temp->next;
	temp = temp->next;
}
}

//task 3
void alternateMerge (Linkedlist& list1, Linkedlist& list2){
	Node<T>*temp = head;
	Node<T>* curr1= list1.head;
	Node<T>* curr2= list2.head;
	while(curr1 != nullptr && curr2 != nullptr )
	 {
	 	Node<T>*next1 = curr1->next;
	 	Node<T>*next2 = curr2->next;
	 	temp->next = curr2;
	 	curr2->next = next1;
	 	curr1 = next1;
	 	curr2 = next2;
	 }
	 
}	

//task 4
void reverseList(){
	Node<T> *prev = nullptr;
	Node<T> *temp = head;
	Node<T>*next = nullptr;
	while(temp != nullptr){
		next = temp->next;
		temp->next = prev;
		prev = temp;
		temp = next;
	}
	head = prev;
}
//task 5
void removeDuplicates(){
	
}
};




int main() {
Linkedlist<int> list;
list.insertathead(4);
list.insertattail(2);
list.insertattail(8);
list.insertattail(1);
list.insertattail(9);
list.insertattail(5);
list.insertattail(6);
list.display();
cout<<list.moveKthNodeToFront(7);
list.display();


//Linkedlist<int> list1;
//list.insertathead(2);
//list.insertattail(2);
//list.insertattail(2);
//list.insertattail(2);
//list.insertattail(8);
//list.insertattail(3);
//list.insertattail(3);
//Linkedlist<int> list3;
//list3.alternateMerge(list,list1);
////list.reverseList();
//list.display();
}
