template <typename T>
class MinPriorityQueue {
    T *arr;
    int capacity;
    int size;

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (arr[parent] > arr[i]) {
                swap(arr[parent], arr[i]);
                i = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int smallest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < size && arr[left] < arr[smallest]) {
                smallest = left;
            }
            if (right < size && arr[right] < arr[smallest]) {
                smallest = right;
            }
            if (smallest != i) {
                swap(arr[i], arr[smallest]);
                i = smallest;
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
    MinPriorityQueue(int cap = 10) {
        capacity = (cap > 0) ? cap : 10;
        size = 0;
        arr = new T[capacity];
    }

    MinPriorityQueue(const MinPriorityQueue<T> &other) {
        capacity = other.capacity;
        size = other.size;
        arr = new T[capacity];
        for (int i = 0; i < size; i++) {
            arr[i] = other.arr[i];
        }
    }

    MinPriorityQueue<T>& operator=(const MinPriorityQueue<T> &other) {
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

    ~MinPriorityQueue() {
        delete[] arr;
    }

    bool isEmpty() const {
        return size == 0;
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
            cout << "MinPriorityQueue is empty!" << endl;
            return T();
        }
        return arr[0];
    }

    T dequeue() {
        if (isEmpty()) {
            cout << "MinPriorityQueue is empty!" << endl;
            return T();
        }
        T minVal = arr[0];
        size--;
        if (size > 0) {
            arr[0] = arr[size];
            heapifyDown(0);
        }
        return minVal;
    }
};