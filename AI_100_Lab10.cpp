#include <iostream>
using namespace std;

// ============================================================
// Task 1: Library Shelf
// ============================================================
namespace task1 {
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int value) {
    if (root == nullptr) return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    // Duplicate values are ignored.
    return root;
}

bool search(Node* root, int key, int& checked) {
    if (root == nullptr) return false;

    checked++;
    if (key == root->data) return true;
    if (key < root->data) return search(root->left, key, checked);
    return search(root->right, key, checked);
}

Node* minNode(Node* root) {
    while (root != nullptr && root->left != nullptr)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int key) {
    if (root == nullptr) return nullptr;

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    } else {
        // Case 1 and Case 2: no left child (leaf or one right child).
        if (root->left == nullptr) {
            Node* child = root->right;
            delete root;
            return child;
        }

        // Case 2: only a left child.
        if (root->right == nullptr) {
            Node* child = root->left;
            delete root;
            return child;
        }

        // Case 3: two children. Replace with inorder successor.
        Node* successor = minNode(root->right);
        root->data = successor->data;
        root->right = deleteNode(root->right, successor->data);
    }
    return root;
}

void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void levelOrder(Node* root) {
    if (root == nullptr) return;

    Node* queue[100];
    int front = 0, back = 0;
    queue[back++] = root;

    while (front < back) {
        Node* current = queue[front++];
        cout << current->data << " ";
        if (current->left != nullptr) queue[back++] = current->left;
        if (current->right != nullptr) queue[back++] = current->right;
    }
}

void printTree(Node* root, int space = 0) {
    if (root == nullptr) return;

    const int gap = 5;
    space += gap;
    printTree(root->right, space);

    cout << "\n";
    for (int i = gap; i < space; i++) cout << " ";
    cout << root->data << "\n";

    printTree(root->left, space);
}

void destroy(Node* root) {
    if (root == nullptr) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

void run() {
    cout << "\n========== TASK 1: LIBRARY SHELF ==========\n";
    int ids[] = {8, 3, 10, 1, 6, 14, 4, 7, 13};
    Node* root = nullptr;

    for (int id : ids) root = insert(root, id);

    cout << "(a) Inorder shelf order: ";
    inorder(root);
    cout << "\n";

    int checked7 = 0;
    bool found7 = search(root, 7, checked7);
    cout << "(b) Search 7: " << (found7 ? "found" : "not found")
         << " (" << checked7 << " nodes checked)\n";

    int checked12 = 0;
    bool found12 = search(root, 12, checked12);
    cout << "    Search 12: " << (found12 ? "found" : "not found")
         << " (" << checked12 << " nodes checked)\n";

    cout << "(c) Initial tree (sideways; right subtree is above):\n";
    printTree(root);

    root = deleteNode(root, 3);
    cout << "\nAfter deleting 3 (two-children case), inorder: ";
    inorder(root);
    cout << "\nTree:\n";
    printTree(root);

    root = deleteNode(root, 8);
    cout << "\nAfter deleting 8 (two-children case), inorder: ";
    inorder(root);
    cout << "\nTree:\n";
    printTree(root);

    root = deleteNode(root, 10);
    cout << "\nAfter deleting 10 (two-children case), inorder: ";
    inorder(root);
    cout << "\nTree:\n";
    printTree(root);

    destroy(root);
}
} // namespace task1


// ============================================================
// Task 2: Exam Results
// ============================================================
namespace task2 {
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int value) {
    if (root == nullptr) return new Node(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    return root;
}

int countNodes(Node* root) {
    if (root == nullptr) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int findMin(Node* root) {
    if (root == nullptr) return -1;
    while (root->left != nullptr) root = root->left;
    return root->data;
}

int findMax(Node* root) {
    if (root == nullptr) return -1;
    while (root->right != nullptr) root = root->right;
    return root->data;
}

void printRange(Node* root, int low, int high) {
    if (root == nullptr) return;

    // Visit the left subtree only if it may contain values >= low.
    if (root->data > low)
        printRange(root->left, low, high);

    if (root->data >= low && root->data <= high)
        cout << root->data << " ";

    // Visit the right subtree only if it may contain values <= high.
    if (root->data < high)
        printRange(root->right, low, high);
}

void destroy(Node* root) {
    if (root == nullptr) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

void run() {
    cout << "\n========== TASK 2: EXAM RESULTS ==========\n";
    int marks[] = {55, 40, 70, 35, 48, 62, 80, 45, 90};
    Node* root = nullptr;

    for (int mark : marks) root = insert(root, mark);

    cout << "(a) Number of students: " << countNodes(root) << "\n";
    cout << "    Lowest mark: " << findMin(root) << "\n";
    cout << "    Highest mark: " << findMax(root) << "\n";

    cout << "(b) Marks in range 50 to 70: ";
    printRange(root, 50, 70);
    cout << "\n";

    cout << "(c) Inorder is sorted because a BST visits left values, root, then right values.\n";
    destroy(root);
}
} // namespace task2


// ============================================================
// Task 3: Shop Price Filter
// ============================================================
namespace task3 {
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int value) {
    if (root == nullptr) return new Node(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    return root;
}

void printSmallestHelper(Node* root, int k, int& printed) {
    if (root == nullptr || printed >= k) return;

    printSmallestHelper(root->left, k, printed);

    if (printed < k) {
        cout << root->data << " ";
        printed++;
    }

    if (printed < k)
        printSmallestHelper(root->right, k, printed);
}

// Prints the k smallest values using inorder traversal and stops early.
void printSmallest(Node* root, int k) {
    int printed = 0;
    if (k <= 0) return;
    printSmallestHelper(root, k, printed);
}

void destroy(Node* root) {
    if (root == nullptr) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

void run() {
    cout << "\n========== TASK 3: SHOP PRICE FILTER ==========\n";
    int prices[] = {500, 200, 800, 100, 300, 700, 900};
    Node* root = nullptr;

    for (int price : prices) root = insert(root, price);

    cout << "Three cheapest prices: ";
    printSmallest(root, 3);
    cout << "\n";

    destroy(root);
}
} // namespace task3


// ============================================================
// Task 4: Company Chart
// ============================================================
namespace task4 {
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int value) {
    if (root == nullptr) return new Node(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    return root;
}

void levelOrderByLevel(Node* root) {
    if (root == nullptr) return;

    Node* queue[100];
    int front = 0, back = 0;
    queue[back++] = root;

    while (front < back) {
        int nodesThisLevel = back - front;
        for (int i = 0; i < nodesThisLevel; i++) {
            Node* current = queue[front++];
            cout << current->data << " ";
            if (current->left != nullptr) queue[back++] = current->left;
            if (current->right != nullptr) queue[back++] = current->right;
        }
        cout << "\n";
    }
}

int countLeaves(Node* root) {
    if (root == nullptr) return 0;
    if (root->left == nullptr && root->right == nullptr) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

// Returns the number of levels: an empty tree has 0 levels.
int height(Node* root) {
    if (root == nullptr) return 0;
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

Node* lca(Node* root, int a, int b) {
    while (root != nullptr) {
        if (a < root->data && b < root->data)
            root = root->left;
        else if (a > root->data && b > root->data)
            root = root->right;
        else
            return root;
    }
    return nullptr;
}

void destroy(Node* root) {
    if (root == nullptr) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

void run() {
    cout << "\n========== TASK 4: COMPANY CHART ==========\n";
    // The lab's example tree: 5, 3, 9, 1, 4, 6, 10, -1, 2.
    int values[] = {5, 3, 9, 1, 4, 6, 10, -1, 2};
    Node* root = nullptr;

    for (int value : values) root = insert(root, value);

    cout << "(a) Management levels:\n";
    levelOrderByLevel(root);

    cout << "(b) Number of leaf employees: " << countLeaves(root) << "\n";
    cout << "    Height (number of management levels): " << height(root) << "\n";

    Node* firstBoss = lca(root, -1, 4);
    Node* secondBoss = lca(root, 6, 10);
    cout << "(c) Lowest common boss of -1 and 4: "
         << (firstBoss ? firstBoss->data : -1) << "\n";
    cout << "    Lowest common boss of 6 and 10: "
         << (secondBoss ? secondBoss->data : -1) << "\n";

    destroy(root);
}
} // namespace task4


// ============================================================
// Task 5: Slow Registration Server
// ============================================================
namespace task5 {
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int value) {
    if (root == nullptr) return new Node(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    return root;
}

void levelOrder(Node* root) {
    if (root == nullptr) return;

    Node* queue[100];
    int front = 0, back = 0;
    queue[back++] = root;

    while (front < back) {
        Node* current = queue[front++];
        cout << current->data << " ";
        if (current->left != nullptr) queue[back++] = current->left;
        if (current->right != nullptr) queue[back++] = current->right;
    }
    cout << "\n";
}

// Builds a balanced BST from a sorted array by selecting each middle value.
Node* build(int values[], int low, int high) {
    if (low > high) return nullptr;

    int middle = low + (high - low) / 2;
    Node* root = new Node(values[middle]);
    root->left = build(values, low, middle - 1);
    root->right = build(values, middle + 1, high);
    return root;
}

// Counts how many existing nodes are checked during a BST search.
int searchSteps(Node* root, int key) {
    int steps = 0;
    while (root != nullptr) {
        steps++;
        if (key == root->data) return steps;
        if (key < root->data) root = root->left;
        else root = root->right;
    }
    return steps;
}

// Returns the number of levels in the tree.
int height(Node* root) {
    if (root == nullptr) return 0;
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

void destroy(Node* root) {
    if (root == nullptr) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

void run() {
    cout << "\n========== TASK 5: SLOW REGISTRATION SERVER ==========\n";

    Node* skewedRoot = nullptr;
    for (int roll = 1; roll <= 7; roll++)
        skewedRoot = insert(skewedRoot, roll);

    cout << "(a) Skewed tree level order: ";
    levelOrder(skewedRoot);
    cout << "    Height (number of levels): " << height(skewedRoot) << "\n";
    cout << "    Searching for 7 checks " << searchSteps(skewedRoot, 7) << " nodes.\n";
    cout << "    Explanation: Sorted insertion sends every new value to the right.\n";
    cout << "    The tree becomes a chain, so search may check every node.\n";

    int sortedValues[] = {1, 2, 3, 4, 5, 6, 7};
    Node* balancedRoot = build(sortedValues, 0, 6);

    cout << "(b,c) Balanced tree level order: ";
    levelOrder(balancedRoot);
    cout << "      Height (number of levels): " << height(balancedRoot) << "\n";
    cout << "      Searching for 7 checks " << searchSteps(balancedRoot, 7) << " nodes.\n";

    destroy(skewedRoot);
    destroy(balancedRoot);
}
} // namespace task5


int main() {
    // Only Task 1 is active by default. Uncomment one task call at a time.
    task1::run();

    // task2::run();
    // task3::run();
    // task4::run();
    // task5::run();

    return 0;
}
