#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <limits>
#include <windows.h> 

using namespace std;

struct Subscriber {
    string phoneNumber;
    string ownerName;
};

struct TreeNode {
    Subscriber data;
    TreeNode* left;
    TreeNode* right;
};

void clearInput() {
    cin.clear();
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
}

int getIntInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "Помилка: введіть коректне числове значення.\n";
        clearInput();
    }
}

TreeNode* createNode(const Subscriber& sub) {
    TreeNode* newNode = new TreeNode;
    newNode->data = sub;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

void addSubscriber(TreeNode*& root, const Subscriber& sub) {
    if (!root) {
        root = createNode(sub);
        return;
    }
    if (sub.phoneNumber < root->data.phoneNumber) {
        addSubscriber(root->left, sub);
    }
    else if (sub.phoneNumber > root->data.phoneNumber) {
        addSubscriber(root->right, sub);
    }
    else {
        root->data.ownerName = sub.ownerName;
    }
}

TreeNode* findMin(TreeNode* root) {
    while (root && root->left != nullptr) {
        root = root->left;
    }
    return root;
}

TreeNode* removeSubscriber(TreeNode* root, const string& phone) {
    if (!root) return root;

    if (phone < root->data.phoneNumber) {
        root->left = removeSubscriber(root->left, phone);
    }
    else if (phone > root->data.phoneNumber) {
        root->right = removeSubscriber(root->right, phone);
    }
    else {
        if (!root->left) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        }
        else if (!root->right) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }
        TreeNode* temp = findMin(root->right);
        root->data = temp->data;
        root->right = removeSubscriber(root->right, temp->data.phoneNumber);
    }
    return root;
}

void printTree(const TreeNode* root) {
    if (root) {
        printTree(root->left);
        cout << "Телефон: " << root->data.phoneNumber
            << " | Власник: " << root->data.ownerName << "\n";
        printTree(root->right);
    }
}

TreeNode* findSubscriber(TreeNode* root, const string& phone) {
    if (!root || root->data.phoneNumber == phone) {
        return root;
    }
    if (phone < root->data.phoneNumber) {
        return findSubscriber(root->left, phone);
    }
    return findSubscriber(root->right, phone);
}

void freeTree(TreeNode*& root) {
    if (root) {
        freeTree(root->left);
        freeTree(root->right);
        delete root;
        root = nullptr;
    }
}

void storeNodes(TreeNode* root, vector<TreeNode*>& nodes) {
    if (!root) return;
    storeNodes(root->left, nodes);
    nodes.push_back(root);
    storeNodes(root->right, nodes);
}

TreeNode* buildBalancedTree(vector<TreeNode*>& nodes, int start, int end) {
    if (start > end) return nullptr;
    int mid = (start + end) / 2;
    TreeNode* root = nodes[mid];
    root->left = buildBalancedTree(nodes, start, mid - 1);
    root->right = buildBalancedTree(nodes, mid + 1, end);
    return root;
}

void balanceTree(TreeNode*& root) {
    vector<TreeNode*> nodes;
    storeNodes(root, nodes);
    int n = nodes.size();
    root = buildBalancedTree(nodes, 0, n - 1);
}

void saveTreePreOrder(const TreeNode* root, ofstream& file) {
    if (!root) return;
    file << root->data.phoneNumber << '\n';
    file << root->data.ownerName << '\n';
    saveTreePreOrder(root->left, file);
    saveTreePreOrder(root->right, file);
}

bool saveTreeToFile(const TreeNode* root, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) return false;
    saveTreePreOrder(root, file);
    file.close();
    return true;
}

bool loadTreeFromFile(TreeNode*& root, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    freeTree(root);
    Subscriber sub;
    while (getline(file, sub.phoneNumber) && getline(file, sub.ownerName)) {
        addSubscriber(root, sub);
    }
    file.close();
    return true;
}

double calculatePayment(int minutes, double ratePerMinute) {
    return minutes * ratePerMinute;
}

void processPaymentRequest(TreeNode* root) {
    string phone;
    cout << "Введіть номер телефону: ";
    getline(cin, phone);

    TreeNode* subNode = findSubscriber(root, phone);
    if (!subNode) {
        cout << "Помилка: абонента з таким номером не знайдено.\n";
        return;
    }

    int minutes = getIntInput("Введіть тривалість розмови (хв): ");
    double rate = 2.50;
    double total = calculatePayment(minutes, rate);

    cout << "\n--- КВИТАНЦІЯ НА ОПЛАТУ ---\n";
    cout << "Абонент: " << subNode->data.ownerName << "\n";
    cout << "Телефон: " << subNode->data.phoneNumber << "\n";
    cout << "До сплати: " << total << " грн.\n";
    cout << "---------------------------\n";
}

void showMenu() {
    cout << "\n=== МЕНЮ (ДЕРЕВО) ===\n";
    cout << "1. Додати абонента\n";
    cout << "2. Вилучити абонента\n";
    cout << "3. Переглянути картотеку (за алфавітом/номером)\n";
    cout << "4. Збалансувати дерево\n";
    cout << "5. Зберегти у файл\n";
    cout << "6. Завантажити з файлу\n";
    cout << "7. Сформувати рахунок за розмову\n";
    cout << "0. Вихід\n";
    cout << "=====================\n";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    TreeNode* root = nullptr;
    int choice;
    string filename, phone;
    Subscriber tempSub;

    do {
        showMenu();
        choice = getIntInput("Оберіть дію: ");

        switch (choice) {
        case 1:
            cout << "Введіть номер телефону: ";
            getline(cin, tempSub.phoneNumber);
            cout << "Введіть ПІБ власника: ";
            getline(cin, tempSub.ownerName);
            addSubscriber(root, tempSub);
            cout << "Абонента додано.\n";
            break;
        case 2:
            cout << "Введіть номер телефону для вилучення: ";
            getline(cin, phone);
            if (findSubscriber(root, phone)) {
                root = removeSubscriber(root, phone);
                cout << "Абонента успішно вилучено.\n";
            }
            else {
                cout << "Абонента не знайдено.\n";
            }
            break;
        case 3:
            cout << "----------------------------------------\n";
            if (!root) cout << "Картотека порожня.\n";
            else printTree(root);
            cout << "----------------------------------------\n";
            break;
        case 4:
            balanceTree(root);
            cout << "Дерево успішно збалансовано.\n";
            break;
        case 5:
            cout << "Введіть ім'я файлу (наприклад, tree_data.txt): ";
            getline(cin, filename);
            if (saveTreeToFile(root, filename)) cout << "Дані збережено.\n";
            else cout << "Помилка запису у файл.\n";
            break;
        case 6:
            cout << "Введіть ім'я файлу (наприклад, tree_data.txt): ";
            getline(cin, filename);
            if (loadTreeFromFile(root, filename)) cout << "Дані завантажено.\n";
            else cout << "Помилка читання файлу.\n";
            break;
        case 7:
            processPaymentRequest(root);
            break;
        case 0:
            cout << "Завершення роботи...\n";
            break;
        default:
            cout << "Невірна дія. Спробуйте ще раз.\n";
        }
    } while (choice != 0);

    freeTree(root);
    return 0;
}