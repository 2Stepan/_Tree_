#include <iostream>
#include <queue>
#include <Windows.h>

using namespace std;

struct Node
{
    int data;
    Node* left;
    Node* right;
};

// Добавление элемента
Node* insertNode(Node* root, int value)
{
    if (root == nullptr)
    {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }

    if (value < root->data)
        root->left = insertNode(root->left, value);
    else if (value > root->data)
        root->right = insertNode(root->right, value);

    return root;
}

// Поиск элемента
Node* searchNode(Node* root, int value)
{
    if (root == nullptr || root->data == value)
        return root;

    if (value < root->data)
        return searchNode(root->left, value);
    else
        return searchNode(root->right, value);
}

// Поиск минимального элемента
Node* findMin(Node* root)
{
    if (root == nullptr)
        return nullptr;

    while (root->left != nullptr)
        root = root->left;

    return root;
}

// Поиск максимального элемента
Node* findMax(Node* root)
{
    if (root == nullptr)
        return nullptr;

    while (root->right != nullptr)
        root = root->right;

    return root;
}

// Удаление элемента
Node* deleteNode(Node* root, int value)
{
    if (root == nullptr)
        return nullptr;

    if (value < root->data)
        root->left = deleteNode(root->left, value);
    else if (value > root->data)
        root->right = deleteNode(root->right, value);
    else
    {
        if (root->left == nullptr)
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr)
        {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

// Прямой обход
void preorder(Node* root)
{
    if (root == nullptr)
        return;

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// Симметричный обход
void inorder(Node* root)
{
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Обратный обход
void postorder(Node* root)
{
    if (root == nullptr)
        return;

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

// Количество узлов
int countNodes(Node* root)
{
    if (root == nullptr)
        return 0;

    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Количество листьев
int countLeaves(Node* root)
{
    if (root == nullptr)
        return 0;

    if (root->left == nullptr && root->right == nullptr)
        return 1;

    return countLeaves(root->left) + countLeaves(root->right);
}

// Высота дерева
int getHeight(Node* root)
{
    if (root == nullptr)
        return 0;

    int left = getHeight(root->left);
    int right = getHeight(root->right);

    if (left > right)
        return left + 1;
    else
        return right + 1;
}

// Сумма элементов
int sumNodes(Node* root)
{
    if (root == nullptr)
        return 0;

    return root->data + sumNodes(root->left) + sumNodes(root->right);
}

// Глубина элемента
int getDepth(Node* root, int value, int depth = 0)
{
    if (root == nullptr)
        return -1;

    if (root->data == value)
        return depth;

    if (value < root->data)
        return getDepth(root->left, value, depth + 1);
    else
        return getDepth(root->right, value, depth + 1);
}

// Поиск родителя
Node* findParent(Node* root, int value)
{
    if (root == nullptr || root->data == value)
        return nullptr;

    if ((root->left != nullptr && root->left->data == value) ||
        (root->right != nullptr && root->right->data == value))
        return root;

    if (value < root->data)
        return findParent(root->left, value);
    else
        return findParent(root->right, value);
}

// Вывод дерева
void printTreeHelper(Node* root, string prefix, bool isLeft)
{
    if (root == nullptr)
        return;

    cout << prefix;

    if (isLeft)
        cout << "|-- ";
    else
        cout << "\\-- ";

    cout << root->data << endl;

    printTreeHelper(root->left, prefix + (isLeft ? "|   " : "    "), true);
    printTreeHelper(root->right, prefix + (isLeft ? "|   " : "    "), false);
}

void printTree(Node* root)
{
    if (root == nullptr)
    {
        cout << "Дерево пустое!\n";
        return;
    }

    cout << root->data << endl;

    printTreeHelper(root->left, "", true);
    printTreeHelper(root->right, "", false);
}

// Очистка дерева
void clearTree(Node*& root)
{
    if (root == nullptr)
        return;

    clearTree(root->left);
    clearTree(root->right);

    delete root;
    root = nullptr;
}

// Меню
void showMenu()
{
    cout << "\n========== МЕНЕДЖЕР ДЕРЕВЬЕВ ==========\n";
    cout << "1. Добавить элемент\n";
    cout << "2. Удалить элемент\n";
    cout << "3. Найти элемент\n";
    cout << "4. Вывести дерево\n";
    cout << "5. Прямой обход (Preorder)\n";
    cout << "6. Симметричный обход (Inorder)\n";
    cout << "7. Обратный обход (Postorder)\n";
    cout << "8. Количество узлов\n";
    cout << "9. Количество листьев\n";
    cout << "10. Высота дерева\n";
    cout << "11. Минимальный элемент\n";
    cout << "12. Максимальный элемент\n";
    cout << "13. Сумма элементов\n";
    cout << "14. Глубина элемента\n";
    cout << "15. Родитель элемента\n";
    cout << "16. Проверить пустоту дерева\n";
    cout << "17. Очистить дерево\n";
    cout << "0. Выход\n";
    cout << "=======================================\n";
    cout << "Выберите действие: ";
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Node* root = nullptr;

    int choice;
    int value;

    do
    {
        showMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Введите значение: ";
            cin >> value;

            if (searchNode(root, value) != nullptr)
                cout << "Такой элемент уже существует!\n";
            else
            {
                root = insertNode(root, value);
                cout << "Элемент добавлен!\n";
            }
            break;

        case 2:
            cout << "Введите значение: ";
            cin >> value;

            if (searchNode(root, value) == nullptr)
                cout << "Элемент не найден!\n";
            else
            {
                root = deleteNode(root, value);
                cout << "Элемент удален!\n";
            }
            break;

        case 3:
            cout << "Введите значение: ";
            cin >> value;

            if (searchNode(root, value) != nullptr)
                cout << "Элемент найден!\n";
            else
                cout << "Элемент не найден!\n";
            break;

        case 4:
            printTree(root);
            break;

        case 5:
            preorder(root);
            cout << endl;
            break;

        case 6:
            inorder(root);
            cout << endl;
            break;

        case 7:
            postorder(root);
            cout << endl;
            break;

        case 8:
            cout << "Количество узлов: " << countNodes(root) << endl;
            break;

        case 9:
            cout << "Количество листьев: " << countLeaves(root) << endl;
            break;

        case 10:
            cout << "Высота дерева: " << getHeight(root) << endl;
            break;

        case 11:
            if (root == nullptr)
                cout << "Дерево пустое!\n";
            else
                cout << "Минимум: " << findMin(root)->data << endl;
            break;

        case 12:
            if (root == nullptr)
                cout << "Дерево пустое!\n";
            else
                cout << "Максимум: " << findMax(root)->data << endl;
            break;

        case 13:
            cout << "Сумма элементов: " << sumNodes(root) << endl;
            break;

        case 14:
            cout << "Введите значение: ";
            cin >> value;

            if (searchNode(root, value) == nullptr)
                cout << "Элемент не найден!\n";
            else
                cout << "Глубина: " << getDepth(root, value) << endl;
            break;

        case 15:
            cout << "Введите значение: ";
            cin >> value;

            if (searchNode(root, value) == nullptr)
                cout << "Элемент не найден!\n";
            else if (root->data == value)
                cout << "У корня нет родителя!\n";
            else
                cout << "Родитель: " << findParent(root, value)->data << endl;
            break;

        case 16:
            if (root == nullptr)
                cout << "Дерево пустое!\n";
            else
                cout << "Дерево содержит элементы!\n";
            break;

        case 17:
            clearTree(root);
            cout << "Дерево очищено!\n";
            break;

        case 0:
            cout << "Завершение программы...\n";
            break;

        default:
            cout << "Неверный пункт меню!\n";
        }

    } while (choice != 0);

    clearTree(root);

    return 0;
}
