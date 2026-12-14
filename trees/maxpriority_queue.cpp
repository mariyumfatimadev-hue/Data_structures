#include <iostream>
using namespace std;

template <typename T>
class MaxPriorityQueue {
    T *arr;
    int capacity;
    int size;

void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (arr[parent] < arr[i]) {
                swap(arr[parent], arr[i]);
                i = parent;
            } else {
                break;
            }
        }
}

void heapifyDown(int i) {
    while (true) {
            int largest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < size && arr[left] > arr[largest]) {
                largest = left;
            }
            if (right < size && arr[right] > arr[largest]) {
                largest = right;
            }
            if (largest != i) {
                swap(arr[i], arr[largest]);
                i = largest;
            } else {
                break;
            }
        }
    }

void resize() {
        int newCapacity = (capacity > 0) ? capacity * 2 : 4;
        T *newArr = new T[newCapacity];
        for (int i = 0; i < size; i++) {
            newArr[i] = arr[i];
        }
        delete[] arr;
        arr = newArr;
        capacity = newCapacity;
    }

public:
MaxPriorityQueue(int cap = 10) {
        capacity = (cap > 0) ? cap : 10;
        size = 0;
        arr = new T[capacity];
}

MaxPriorityQueue(const MaxPriorityQueue<T> &other) {
        capacity = other.capacity;
        size = other.size;
        arr = new T[capacity];
        for (int i = 0; i < size; i++) {
            arr[i] = other.arr[i];
        }
}
bool isEmpty() { return size == 0; }
bool isFull() { return size == capacity; }
T front() {
        if (isEmpty()) return T();
        return arr[0];
    }
MaxPriorityQueue<T>& operator=(const MaxPriorityQueue<T> &other) {
        if (this != &other) {
            delete[] arr;
            capacity = other.capacity;
            size = other.size;
            arr = new T[capacity];
            for (int i = 0; i < size; i++) {
                arr[i] = other.arr[i];
            }
        }
        return *this;
}

~MaxPriorityQueue() {
        delete[] arr;
}
int getSize() const {
        return size;
}

void enqueue(const T &val) {
        if (size == capacity) {
            resize();
        }
        arr[size] = val;
        heapifyUp(size);
        size++;
}

T peek() const {
        if (isEmpty()) {
            cout << "PriorityQueue is empty" << endl;
            return T();
        }
        return arr[0];
}

T dequeue() {
        if (isEmpty()) {
            cout << "PriorityQueue is empty!" << endl;
            return T();
        }
        T maxVal = arr[0];
        size--;
        if (size > 0) {
            arr[0] = arr[size];
            heapifyDown(0);
        }
        return maxVal;
}
};

struct PrintJob {
    int jobId;
    int priority;
    string docname;
PrintJob(int id = 0, int prio = 0, string n = "")
        : jobId(id), priority(prio) , docname(n){}
bool operator<(const PrintJob& other) const {
    return priority < other.priority;
}        
bool operator >(const PrintJob& other) const {
    return priority > other.priority;
}
};
class sharedprinter{
private:
    MaxPriorityQueue<PrintJob> pq;
    int nextId;

public:

sharedprinter(int cap = 100) : pq(cap), nextId(1) {}
void submitJob(string docName, int priority) {
        if (pq.isFull()) {
            cout << "Printer queue full! Job dropped: " << docName << "\n";
            return;
        }
        PrintJob job(nextId++ ,priority, docName);
        pq.enqueue(job);
}
void printNextJob() {
        if (pq.isEmpty()) {
            cout << "No print jobs in queue";
            return;
        }
    PrintJob job = pq.dequeue();
cout<<job.jobId<<job.docname<<job.priority;
}
void showNextJob() {
        if (pq.isEmpty()) {
            cout << "Queue is empty";
            return;
        }
    PrintJob job = pq.front(); 
    cout<< job.jobId  << job.docname << job.priority;
}
};
int main() {
sharedprinter printer(10);

    printer.submitJob("Lab_Report.pdf", 2);
    printer.submitJob("Urgent_Exam.docx", 9);
    printer.submitJob("Slides.pptx", 5);
    printer.showNextJob();
    return 0;
}