#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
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

TreeNode* findSubscriber(TreeNode* root, const string& phone) {
    if (!root || root->data.phoneNumber == phone) {
        return root;
    }
    if (phone < root->data.phoneNumber) {
        return findSubscriber(root->left, phone);
    }
    return findSubscriber(root->right, phone);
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

double calculatePayment(int minutes, double ratePerMinute) {
    return minutes * ratePerMinute;
}

void freeTree(TreeNode*& root) {
    if (root) {
        freeTree(root->left);
        freeTree(root->right);
        delete root;
        root = nullptr;
    }
}

namespace UnitTestTree
{
    TEST_CLASS(BinaryTreeVariant18Tests)
    {
    public:

        TEST_METHOD(Test_CreateNode)
        {
            Subscriber sub = { "0991234567", "Іванов Іван" };
            TreeNode* node = createNode(sub);

            Assert::IsNotNull(node);
            Assert::AreEqual(string("0991234567"), node->data.phoneNumber);
            Assert::AreEqual(string("Іванов Іван"), node->data.ownerName);
            Assert::IsNull(node->left);
            Assert::IsNull(node->right);

            delete node;
        }

        TEST_METHOD(Test_AddSubscriber)
        {
            TreeNode* root = nullptr;

            addSubscriber(root, { "555", "Root" });
            addSubscriber(root, { "333", "LeftChild" });
            addSubscriber(root, { "777", "RightChild" });

            Assert::IsNotNull(root);
            Assert::AreEqual(string("555"), root->data.phoneNumber);

            Assert::IsNotNull(root->left);
            Assert::AreEqual(string("333"), root->left->data.phoneNumber);

            Assert::IsNotNull(root->right);
            Assert::AreEqual(string("777"), root->right->data.phoneNumber);

            freeTree(root);
        }

        TEST_METHOD(Test_FindSubscriber)
        {
            TreeNode* root = nullptr;
            addSubscriber(root, { "222", "User2" });
            addSubscriber(root, { "111", "User1" });
            addSubscriber(root, { "333", "User3" });

            TreeNode* found = findSubscriber(root, "333");
            Assert::IsNotNull(found);
            Assert::AreEqual(string("User3"), found->data.ownerName);

            TreeNode* notFound = findSubscriber(root, "999");
            Assert::IsNull(notFound);

            freeTree(root);
        }

        

        TEST_METHOD(Test_BalanceTree)
        {
            TreeNode* root = nullptr;
            addSubscriber(root, { "111", "A" });
            addSubscriber(root, { "222", "B" });
            addSubscriber(root, { "333", "C" });
            addSubscriber(root, { "444", "D" });
            addSubscriber(root, { "555", "E" });

            Assert::AreEqual(string("111"), root->data.phoneNumber);

            balanceTree(root);

            Assert::IsNotNull(root);
            Assert::AreEqual(string("333"), root->data.phoneNumber);

            Assert::IsNotNull(root->left);
            Assert::IsNotNull(root->right);

            freeTree(root);
        }

        TEST_METHOD(Test_CalculatePayment)
        {
            int minutes = 20;
            double rate = 2.50;
            double expected = 50.00;

            double actual = calculatePayment(minutes, rate);

            Assert::AreEqual(expected, actual, 0.001, L"Розрахунок вартості дзвінка невірний");
        }
    };
}