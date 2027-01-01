#include <iostream>
using namespace std;

// ------------------------------------------------------------
// Shared Max-Heap implementation used by Tasks 1, 3 and 4.
// ------------------------------------------------------------
class MaxHeap {
private:
    int arr[100];
    int size;

    void heapifyDown(int i) {
        while (true) {
            int largest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < size && arr[left] > arr[largest])
                largest = left;
            if (right < size && arr[right] > arr[largest])
                largest = right;

            if (largest != i) {
                swap(arr[i], arr[largest]);
                i = largest;
            } else {
                break;
            }
        }
    }

public:
    MaxHeap() : size(0) {}

    void insert(int value) {
        if (size >= 100) {
            cout << "Heap is full; cannot insert " << value << ".\n";
            return;
        }

        int i = size;
        arr[size] = value;
        size++;

        // Heapify up: move the new value toward the root if it is larger.
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (arr[i] > arr[parent]) {
                swap(arr[i], arr[parent]);
                i = parent;
            } else {
                break;
            }
        }
    }

    int deleteMax() {
        if (size == 0) {
            cout << "Heap is empty.\n";
            return -1;
        }

        int maximum = arr[0];
        arr[0] = arr[size - 1];
        size--;
        if (size > 0)
            heapifyDown(0);
        return maximum;
    }

    int peek() const {
        return (size == 0) ? -1 : arr[0];
    }

    void buildHeap(const int values[], int n) {
        if (n > 100) {
            cout << "Input is too large for this heap.\n";
            n = 100;
        }
        size = n;
        for (int i = 0; i < n; i++)
            arr[i] = values[i];

        // Start at the last parent and move back to the root.
        for (int i = size / 2 - 1; i >= 0; i--)
            heapifyDown(i);
    }

    void heapSort() {
        int originalSize = size;
        while (size > 1) {
            swap(arr[0], arr[size - 1]);
            size--;
            heapifyDown(0);
        }
        size = originalSize; // Keep all sorted values available for display.
    }

    void display() const {
        for (int i = 0; i < size; i++)
            cout << arr[i] << (i + 1 == size ? "" : " ");
        cout << '\n';
    }

    bool empty() const {
        return size == 0;
    }
};

// ------------------------------------------------------------
// Task 2: Min-Heap. It uses the same array representation,
// but the comparison signs are reversed.
// ------------------------------------------------------------
class MinHeap {
private:
    int arr[100];
    int size;

    void heapifyDown(int i) {
        while (true) {
            int smallest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < size && arr[left] < arr[smallest])
                smallest = left;
            if (right < size && arr[right] < arr[smallest])
                smallest = right;

            if (smallest != i) {
                swap(arr[i], arr[smallest]);
                i = smallest;
            } else {
                break;
            }
        }
    }

public:
    MinHeap() : size(0) {}

    void insert(int value) {
        if (size >= 100) {
            cout << "Heap is full; cannot insert " << value << ".\n";
            return;
        }

        int i = size;
        arr[size] = value;
        size++;

        // Heapify up: move the new value upward if it is smaller.
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (arr[i] < arr[parent]) {
                swap(arr[i], arr[parent]);
                i = parent;
            } else {
                break;
            }
        }
    }

    int deleteMin() {
        if (size == 0) {
            cout << "Heap is empty.\n";
            return -1;
        }

        int minimum = arr[0];
        arr[0] = arr[size - 1];
        size--;
        if (size > 0)
            heapifyDown(0);
        return minimum;
    }

    void display() const {
        for (int i = 0; i < size; i++)
            cout << arr[i] << (i + 1 == size ? "" : " ");
        cout << '\n';
    }
};

// ------------------------------------------------------------
// Task 5: Plain Binary Search Tree (no rotations).
// ------------------------------------------------------------
struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;

    explicit BSTNode(int value) : key(value), left(NULL), right(NULL) {}
};

BSTNode* bstInsert(BSTNode* root, int value) {
    if (root == NULL)
        return new BSTNode(value);

    if (value < root->key)
        root->left = bstInsert(root->left, value);
    else if (value > root->key)
        root->right = bstInsert(root->right, value);

    return root;
}

int bstHeight(BSTNode* root) {
    if (root == NULL)
        return 0;
    return 1 + max(bstHeight(root->left), bstHeight(root->right));
}

void printBSTPreorder(BSTNode* root) {
    if (root == NULL)
        return;
    cout << root->key << " ";
    printBSTPreorder(root->left);
    printBSTPreorder(root->right);
}

// ------------------------------------------------------------
// Task 5: AVL tree. Height of an empty subtree is 0.
// ------------------------------------------------------------
struct AVLNode {
    int key;
    int height;
    AVLNode* left;
    AVLNode* right;

    explicit AVLNode(int value)
        : key(value), height(1), left(NULL), right(NULL) {}
};

int avlHeight(AVLNode* node) {
    return node == NULL ? 0 : node->height;
}

void updateAVLHeight(AVLNode* node) {
    node->height = 1 + max(avlHeight(node->left), avlHeight(node->right));
}

int balanceFactor(AVLNode* node) {
    return node == NULL ? 0 : avlHeight(node->left) - avlHeight(node->right);
}

AVLNode* rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* middleSubtree = x->right;

    x->right = y;
    y->left = middleSubtree;

    updateAVLHeight(y);
    updateAVLHeight(x);
    return x;
}

AVLNode* rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* middleSubtree = y->left;

    y->left = x;
    x->right = middleSubtree;

    updateAVLHeight(x);
    updateAVLHeight(y);
    return y;
}

AVLNode* avlInsert(AVLNode* root, int value) {
    if (root == NULL)
        return new AVLNode(value);

    if (value < root->key)
        root->left = avlInsert(root->left, value);
    else if (value > root->key)
        root->right = avlInsert(root->right, value);
    else
        return root; // Ignore duplicate keys.

    updateAVLHeight(root);
    int balance = balanceFactor(root);

    // Left-Left case.
    if (balance > 1 && value < root->left->key)
        return rotateRight(root);

    // Right-Right case.
    if (balance < -1 && value > root->right->key)
        return rotateLeft(root);

    // Left-Right case.
    if (balance > 1 && value > root->left->key) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    // Right-Left case.
    if (balance < -1 && value < root->right->key) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

void printAVLPreorder(AVLNode* root) {
    if (root == NULL)
        return;
    cout << root->key << " ";
    printAVLPreorder(root->left);
    printAVLPreorder(root->right);
}

// ------------------------------------------------------------
// Task 1: Trace a Max-Heap by inserting the given values,
// then delete the maximum twice.
// ------------------------------------------------------------
void task1() {
    cout << "TASK 1: TRACE A MAX-HEAP\n";
    MaxHeap heap;
    int keys[] = {25, 14, 30, 8, 40, 19};

    for (int i = 0; i < 6; i++) {
        heap.insert(keys[i]);
        cout << "After inserting " << keys[i] << ": ";
        heap.display();
    }

    for (int i = 1; i <= 2; i++) {
        cout << "Deleted maximum: " << heap.deleteMax() << '\n';
        cout << "Heap after deletion " << i << ": ";
        heap.display();
    }
}

// ------------------------------------------------------------
// Task 2: Build a Min-Heap by insertion and delete the minimum
// three times. The array is printed after every operation.
// ------------------------------------------------------------
void task2() {
    cout << "TASK 2: CONVERT TO A MIN-HEAP\n";
    MinHeap heap;
    int keys[] = {50, 30, 40, 10, 20, 35, 60};

    for (int i = 0; i < 7; i++) {
        heap.insert(keys[i]);
        cout << "After inserting " << keys[i] << ": ";
        heap.display();
    }

    for (int i = 1; i <= 3; i++) {
        cout << "Deleted minimum: " << heap.deleteMin() << '\n';
        cout << "Heap after deletion " << i << ": ";
        heap.display();
    }

    cout << "Min-Heap changes: use '<' instead of '>' in heapify-up "
         << "and choose the smaller child in heapify-down.\n";
}

// ------------------------------------------------------------
// Task 3: Hospital emergency queue. Higher severity is treated
// first. Extension assumption: new patients arrive after the
// first three patients have been treated.
// ------------------------------------------------------------
void task3() {
    cout << "TASK 3: HOSPITAL EMERGENCY PRIORITY QUEUE\n";
    MaxHeap patients;
    int severities[] = {3, 9, 4, 7, 1, 8, 5, 2};

    for (int i = 0; i < 8; i++)
        patients.insert(severities[i]);

    cout << "Treatment order without extension: ";
    MaxHeap original = patients; // Copy the heap to preserve the initial queue.
    while (!original.empty())
        cout << original.deleteMax() << " ";
    cout << '\n';

    cout << "Extension: treat first three patients, then new patients arrive.\n";
    for (int i = 0; i < 3; i++)
        cout << "Treated: " << patients.deleteMax() << '\n';

    int newPatients[] = {6, 10, 2};
    for (int i = 0; i < 3; i++) {
        patients.insert(newPatients[i]);
        cout << "New patient severity " << newPatients[i] << " added.\n";
    }

    cout << "Remaining treatment order: ";
    while (!patients.empty())
        cout << patients.deleteMax() << " ";
    cout << '\n';
}

// ------------------------------------------------------------
// Task 4: Build a heap directly from the scores (not by
// repeated insertion), remove the top three, then rebuild and
// heap-sort the original scores.
// ------------------------------------------------------------
void task4() {
    cout << "TASK 4: TOP 3 SCORES AND HEAP SORT\n";
    int scores[] = {72, 45, 91, 60, 88, 33, 79, 95, 50, 67};
    const int count = 10;

    MaxHeap heap;
    heap.buildHeap(scores, count);
    cout << "Heap after buildHeap: ";
    heap.display();

    cout << "Top three scores: ";
    for (int i = 0; i < 3; i++)
        cout << heap.deleteMax() << (i == 2 ? "\n" : " ");

    heap.buildHeap(scores, count);
    cout << "Heap rebuilt: ";
    heap.display();

    heap.heapSort();
    cout << "Sorted scores: ";
    heap.display();
}

// ------------------------------------------------------------
// Task 5: Insert sorted values 1 to 10 into a plain BST and an
// AVL tree, then compare their heights and roots.
// ------------------------------------------------------------
void task5() {
    cout << "TASK 5: WHY BALANCED TREES MATTER\n";
    BSTNode* bstRoot = NULL;
    AVLNode* avlRoot = NULL;

    for (int key = 1; key <= 10; key++) {
        bstRoot = bstInsert(bstRoot, key);
        avlRoot = avlInsert(avlRoot, key);
    }

    cout << "Plain BST height: " << bstHeight(bstRoot) << '\n';
    cout << "Plain BST preorder: ";
    printBSTPreorder(bstRoot);
    cout << '\n';

    cout << "AVL tree height: " << avlHeight(avlRoot) << '\n';
    cout << "AVL tree root: " << avlRoot->key << '\n';
    cout << "AVL preorder: ";
    printAVLPreorder(avlRoot);
    cout << '\n';
}

// ------------------------------------------------------------
// MAIN: Only Task 1 is active by default.
// To run another task, comment out task1() and uncomment
// exactly one of task2(), task3(), task4(), or task5().
// ------------------------------------------------------------
int main() {
    task1();

    // task2();
    // task3();
    // task4();
    // task5();

    return 0;
}
