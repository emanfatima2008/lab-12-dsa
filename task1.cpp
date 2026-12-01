#include <iostream>
using namespace std;

// Structure of an AVL Tree Node
struct Node
{
    int data;
    int height;
    int count;

    Node* left;
    Node* right;

    Node(int value)
    {
        data = value;
        height = 1;
        count = 1;

        left = NULL;
        right = NULL;
    }
};

// Get height of a node
int getHeight(Node* root)
{
    if (root == NULL)
        return 0;

    return root->height;
}

// Get maximum of two integers
int maxValue(int a, int b)
{
    return (a > b) ? a : b;
}

// Calculate balance factor
int getBalance(Node* root)
{
    if (root == NULL)
        return 0;

    return getHeight(root->left) - getHeight(root->right);
}

// Update height of a node
void updateHeight(Node* root)
{
    if (root != NULL)
    {
        root->height = 1 + maxValue(
            getHeight(root->left),
            getHeight(root->right)
        );
    }
}

// Right Rotation (LL Case)
Node* rightRotate(Node* y)
{
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);

    return x;
}

// Left Rotation (RR Case)
Node* leftRotate(Node* x)
{
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    return y;
}

// Insert a new element
Node* insert(Node* root, int value)
{
    if (root == NULL)
        return new Node(value);

    if (value < root->data)
    {
        root->left = insert(root->left, value);
    }
    else if (value > root->data)
    {
        root->right = insert(root->right, value);
    }
    else
    {
        root->count++;
        return root;
    }

    updateHeight(root);

    int balance = getBalance(root);

    // LL Case
    if (balance > 1 && value < root->left->data)
        return rightRotate(root);

    // RR Case
    if (balance < -1 && value > root->right->data)
        return leftRotate(root);

    // LR Case
    if (balance > 1 && value > root->left->data)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if (balance < -1 && value < root->right->data)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Find the smallest node
Node* findMin(Node* root)
{
    Node* current = root;

    while (current != NULL && current->left != NULL)
        current = current->left;

    return current;
}

// Remove an entire node, including all its duplicates
Node* removeAll(Node* root, int value)
{
    if (root == NULL)
        return root;

    if (value < root->data)
        root->left = removeAll(root->left, value);

    else if (value > root->data)
        root->right = removeAll(root->right, value);

    else
    {
        if (root->left == NULL || root->right == NULL)
        {
            Node* temp = root->left ? root->left : root->right;

            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);

        root->data = temp->data;
        root->count = temp->count;

        root->right = removeAll(root->right, temp->data);
    }

    updateHeight(root);

    int balance = getBalance(root);

    // LL Case
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // LR Case
    if (balance > 1 && getBalance(root->left) < 0)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR Case
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // RL Case
    if (balance < -1 && getBalance(root->right) > 0)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Delete one occurrence of an element
Node* deleteNode(Node* root, int value)
{
    if (root == NULL)
        return root;

    if (value < root->data)
        root->left = deleteNode(root->left, value);

    else if (value > root->data)
        root->right = deleteNode(root->right, value);

    else
    {
        // More than one occurrence exists
        if (root->count > 1)
        {
            root->count--;
            return root;
        }

        // Node has zero or one child
        if (root->left == NULL || root->right == NULL)
        {
            Node* temp = root->left ? root->left : root->right;

            delete root;
            return temp;
        }

        // Node has two children
        Node* temp = findMin(root->right);

        root->data = temp->data;
        root->count = temp->count;

        root->right = removeAll(root->right, temp->data);
    }

    if (root == NULL)
        return root;

    updateHeight(root);

    int balance = getBalance(root);

    // LL Case
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // LR Case
    if (balance > 1 && getBalance(root->left) < 0)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR Case
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // RL Case
    if (balance < -1 && getBalance(root->right) > 0)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Displaying tree sideways
void displayTree(Node* root, int space = 0)
{
    if (root == NULL)
        return;

    space += 5;

    displayTree(root->right, space);

    cout << endl;

    for (int i = 5; i < space; i++)
        cout << " ";

    cout << root->data;

    if (root->count > 1)
        cout << "(" << root->count << ")";

    cout << endl;

    displayTree(root->left, space);
}

// Counting total elements including duplicates
int countNodes(Node* root)
{
    if (root == NULL)
        return 0;

    return root->count +
           countNodes(root->left) +
           countNodes(root->right);
}

// Store elements in descending order
void collectLargest(Node* root, int result[], int k, int& index)
{
    if (root == NULL || index >= k)
        return;

    collectLargest(root->right, result, k, index);

    for (int i = 0; i < root->count && index < k; i++)
        result[index++] = root->data;

    collectLargest(root->left, result, k, index);
}

// Store elements in ascending order
void collectSmallest(Node* root, int result[], int k, int& index)
{
    if (root == NULL || index >= k)
        return;

    collectSmallest(root->left, result, k, index);

    for (int i = 0; i < root->count && index < k; i++)
        result[index++] = root->data;

    collectSmallest(root->right, result, k, index);
}

// Query top K elements
void queryTopK(Node* root, int k, int choice)
{
    int total = countNodes(root);

    if (k <= 0 || k > total)
    {
        cout << "Invalid K value!" << endl;
        return;
    }

    int* result = new int[k];
    int index = 0;

    if (choice == 2)
        collectSmallest(root, result, k, index);

    else
        collectLargest(root, result, k, index);

    cout << "\nTop " << k << " elements: ";

    long long sum = 0;

    for (int i = 0; i < index; i++)
    {
        cout << result[i] << " ";
        sum += result[i];
    }

    cout << endl;

    if (choice == 3)
        cout << "Sum of top " << k << " elements: " << sum << endl;

    delete[] result;
}

// Delete top K elements
void deleteTopK(Node*& root, int k, int choice)
{
    int total = countNodes(root);

    if (k <= 0 || k > total)
    {
        cout << "Invalid K value!" << endl;
        return;
    }

    cout << "\nDeleting top " << k << " elements...\n";

    for (int i = 0; i < k; i++)
    {
        Node* temp = root;

        // Find the element to delete
        if (choice == 2)
        {
            temp = findMin(root);
        }
        else
        {
            while (temp->right != NULL)
                temp = temp->right;
        }

        int value = temp->data;

        cout << "\nDeleting: " << value << endl;

        root = deleteNode(root, value);

        cout << "Tree after deletion:\n";

        displayTree(root);
        cout << endl;
    }
}

// Update an existing element
void updateNode(Node*& root, int oldValue, int newValue)
{
    Node* current = root;

    while (current != NULL && current->data != oldValue)
    {
        if (oldValue < current->data)
            current = current->left;
        else
            current = current->right;
    }

    if (current == NULL)
    {
        cout << "Element not found!" << endl;
        return;
    }

    root = deleteNode(root, oldValue);
    root = insert(root, newValue);

    cout << "\nTree after update:\n";
    displayTree(root);
}

// Main Function
int main()
{
    Node* root = NULL;

    int choice;
    int value;
    int k;
    int n;

    cout << "_______AVL TREE________\n";

    // Insert multiple elements
    cout << "\nHow many elements do you want to insert? ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter element " << i + 1 << ": ";
        cin >> value;
        root = insert(root, value);
        cout << "\nTree after insertion:\n";
        displayTree(root);

    }
    do
    {
        cout << "\n========== MENU ==========\n";

        cout << "1. Insert element\n";
        cout << "2. Display AVL Tree\n";
        cout << "3. Query Top K Elements\n";
        cout << "4. Delete Top K Elements\n";
        cout << "5. Update an Element\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter value: ";
                cin >> value;

                root = insert(root, value);

                cout << "\nTree after insertion:\n";
                displayTree(root);
                break;

            case 2:
                cout << "\nCurrent AVL Tree:\n";
                displayTree(root);
                cout << endl;
                break;

            case 3:
            {
                int criterion;

                cout << "\nSelect criterion:\n";
                cout << "1. Maximum (K largest)\n";
                cout << "2. Minimum (K smallest)\n";
                cout << "3. Sum of K largest\n";

                cout << "Enter choice: ";
                cin >> criterion;

                if (criterion < 1 || criterion > 3)
                {
                    cout << "Invalid criterion!" << endl;
                    break;
                }

                cout << "Enter K: ";
                cin >> k;

                queryTopK(root, k, criterion);
                break;
            }

            case 4:
            {
                int criterion;

                cout << "\nDelete according to:\n";
                cout << "1. Maximum (largest elements)\n";
                cout << "2. Minimum (smallest elements)\n";
                cout << "3. Maximum (largest elements)\n";

                cout << "Enter choice: ";
                cin >> criterion;

                if (criterion < 1 || criterion > 3)
                {
                    cout << "Invalid criterion!" << endl;
                    break;
                }

                cout << "Enter K: ";
                cin >> k;

                deleteTopK(root, k, criterion);
                break;
            }

            case 5:
            {
                int oldValue, newValue;

                cout << "Enter existing value: ";
                cin >> oldValue;

                cout << "Enter new value: ";
                cin >> newValue;

                updateNode(root, oldValue, newValue);
                break;
            }

            case 6:
                cout << "\nProgram terminated.\n";
                break;

            default:
                cout << "\nInvalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
