// Simple SQL-like interpreter using AVL Trees in C++
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <sstream>
#include <fstream>
#include <algorithm>
using namespace std;

struct Row{
    vector<string> values;
    Row(const vector<string>& v) : values(v) {}
};

struct RowNode{
    Row* row;
    RowNode* left;
    RowNode* right;
    int height;
    RowNode(Row* r){
        row=r;
        left=right= nullptr;
        height=1;
    }
};

    RowNode* root = nullptr;

    int height(RowNode* node) {
        return node ? node->height : 0;
    }

    int getBalance(RowNode* node) {
        return node ? height(node->left) - height(node->right) : 0;
    }

    void updateHeight(RowNode* node) {
        node->height = 1 + max(height(node->left), height(node->right));
    }
    RowNode* rightRotate(RowNode* y) {
        RowNode* x = y->left;
        RowNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        return x;
    }

    RowNode* leftRotate(RowNode* x) {
        RowNode* y = x->right;
        RowNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;
        return y;
    }

    RowNode* insert(RowNode* node, shared_ptr<Row> row) {
        if (!node) return new RowNode(row);
        if (row->values[0] < node->row->values[0])
            node->left = insert(node->left, row);
        else
            node->right = insert(node->right, row);

        node->height = 1 + max(height(node->left), height(node->right));
        int balance = getBalance(node);

        if (balance > 1 && row->values[0] < node->left->row->values[0])
            return rightRotate(node);
        if (balance < -1 && row->values[0] > node->right->row->values[0])
            return leftRotate(node);
        if (balance > 1 && row->values[0] > node->left->row->values[0]) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && row->values[0] < node->right->row->values[0]) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    void inOrder(RowNode* node) {
        if (!node) return;
        inOrder(node->left);
        for (const string& val : node->row->values) cout << val << " ";
        cout << endl;
        inOrder(node->right);
    }
// Table
struct Table {
    string name;
    vector<string> columns;
    vector<string> types;



    Table(string n, vector<string> cols, vector<string> t) {
        name = n;
        columns = cols;
        types = t;
    }
};

// AVL Node for tables
struct TableNode{
    shared_ptr<Table> table;
    TableNode* left;
    TableNode* right;
    int height;
    // Constructor
    TableNode(shared_ptr<Table> t) {
        table = t;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};




    int height(TableNode* node) {
        return node ? node->height : 0;
    }

    int getBalance(TableNode* node) {
        return node ? height(node->left) - height(node->right) : 0;
    }

    void updateHeight(TableNode* node) {
        node->height = 1 + max(height(node->left), height(node->right));
    }
    TableNode* rightRotate(TableNode* y) {
        TableNode* x = y->left;
        TableNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        return x;
    }

    TableNode* leftRotate(TableNode* x) {
        TableNode* y = x->right;
        TableNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;
        return y;
    }
    TableNode* insert(TableNode* node, shared_ptr<Table> table) {
        if (!node) return new TableNode(table);
        if (table->name < node->table->name)
            node->left = insert(node->left, table);
        else
            node->right = insert(node->right, table);

        node->height = 1 + max(height(node->left), height(node->right));
        int balance = getBalance(node);

        if (balance > 1 && table->name < node->left->table->name)
            return rightRotate(node);
        if (balance < -1 && table->name > node->right->table->name)
            return leftRotate(node);
        if (balance > 1 && table->name > node->left->table->name) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && table->name < node->right->table->name) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    TableNode* find(TableNode* node, const string& name) {
        if (!node || node->table->name == name) return node;
        if (name < node->table->name) return find(node->left, name);
        return find(node->right, name);
    }


TableNode* findTable(TableNode* root, const string& name) {
    if (!root) return nullptr;
    if (root->table->name == name) return root;
    if (name < root->table->name) return findTable(root->left, name);
    return findTable(root->right, name);
}
void listTables(TableNode* root) {
    if (!root) return;
    listTables(root->left);
    cout << root->table->name << endl;
    listTables(root->right);
}

vector<string> split(const string& str, char delim) {
    vector<string> tokens;
    stringstream ss(str);
    string item;
    while (getline(ss, item, delim)) {
        item.erase(remove_if(item.begin(), item.end(), ::isspace), item.end());
        tokens.push_back(item);
    }
    return tokens;
}
int main() {
    TableNode* tableRoot = nullptr;
    string line;
    cout << "Enter SQL-like commands (EXIT to quit):\n";
    while (true) {
        cout << ">> ";
        getline(cin, line);
        if (line == "EXIT") break;



        if (line.empty()) continue;
        transform(line.begin(), line.end(), line.begin(), ::tolower);

        if (line.find("create table") == 0) {
            size_t nameStart = line.find("table") + 6;
            size_t nameEnd = line.find("(", nameStart);
            string tableName = line.substr(nameStart, nameEnd - nameStart);
            tableName.erase(remove_if(tableName.begin(), tableName.end(), ::isspace), tableName.end());
            string cols = line.substr(nameEnd + 1, line.find(")") - nameEnd - 1);
            istringstream ss(cols);
            string col;
            vector<string> colNames, colTypes;
            while (getline(ss, col, ',')) {
                istringstream sc(col);
                string type, name;
                sc >> type >> name;
                colTypes.push_back(type);
                colNames.push_back(name);
            }
            db.insert(make_shared<Table>(tableName, colNames, colTypes));
            cout << "Table " << tableName << " created.\n";
        }
    }
    else if (input == "SHOW TABLES;") {
        listTables(tableRoot);
    }
    else {
        cout << "Invalid command.\n";
    }

return 0;
}