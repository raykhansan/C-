#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <memory>
using namespace std;

struct Row {
    vector<string> values;
    Row(const vector<string>& v) : values(v) {}
};

struct RowNode {
    shared_ptr<Row> row;
    RowNode* left;
    RowNode* right;
    int height;
    RowNode(shared_ptr<Row> r) : row(r), left(nullptr), right(nullptr), height(1) {}
};

class RowAVL {
public:
    RowNode* root = nullptr;

private:
    int height(RowNode* node) { return node ? node->height : 0; }

    int getBalance(RowNode* node) { return node ? height(node->left) - height(node->right) : 0; }

    void updateHeight(RowNode* node) {
        node->height = 1 + max(height(node->left), height(node->right));
    }

    RowNode* rightRotate(RowNode* y) {
        RowNode* x = y->left;
        RowNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    RowNode* leftRotate(RowNode* x) {
        RowNode* y = x->right;
        RowNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    RowNode* insert(RowNode* node, shared_ptr<Row> row) {
        if (!node) return new RowNode(row);
        if (row->values[0] < node->row->values[0])
            node->left = insert(node->left, row);
        else if (row->values[0] > node->row->values[0])
            node->right = insert(node->right, row);
        else
            return node; // Duplicate key, no insertion

        updateHeight(node);
        int balance = getBalance(node);

        if (balance > 1 && row->values[0] < node->left->row->values[0]) return rightRotate(node);
        if (balance < -1 && row->values[0] > node->right->row->values[0]) return leftRotate(node);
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

    bool exists(RowNode* node, const string& id) {
        if (!node) return false;
        if (node->row->values[0] == id) return true;
        if (id < node->row->values[0])
            return exists(node->left, id);
        return exists(node->right, id);
    }

    void inOrder(RowNode* node) {
        if (!node) return;
        inOrder(node->left);
        for (const string& val : node->row->values)
            cout << val << "\t";
        cout << endl;
        inOrder(node->right);
    }

public:
    bool exists(const string& id) {
        return exists(root, id);
    }

    // Returns true if inserted, false if duplicate
    bool insert(shared_ptr<Row> row) {
        if (exists(row->values[0])) {
            return false;
        }
        root = insert(root, row);
        return true;
    }

    void print() {
        inOrder(root);
    }
};

struct Table {
    string name;
    vector<string> columns;
    vector<string> types;
    RowAVL rows;
    Table(string n, vector<string> cols, vector<string> t) : name(n), columns(cols), types(t) {}
};

struct TableNode {
    shared_ptr<Table> table;
    TableNode* left;
    TableNode* right;
    int height;
    TableNode(shared_ptr<Table> t) : table(t), left(nullptr), right(nullptr), height(1) {}
};

class TableAVL {
public:
    TableNode* root = nullptr;

private:
    int height(TableNode* node) { return node ? node->height : 0; }

    int getBalance(TableNode* node) { return node ? height(node->left) - height(node->right) : 0; }

    void updateHeight(TableNode* node) {
        node->height = 1 + max(height(node->left), height(node->right));
    }

    TableNode* rightRotate(TableNode* y) {
        TableNode* x = y->left;
        TableNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    TableNode* leftRotate(TableNode* x) {
        TableNode* y = x->right;
        TableNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    TableNode* insert(TableNode* node, shared_ptr<Table> table) {
        if (!node) return new TableNode(table);
        if (table->name < node->table->name)
            node->left = insert(node->left, table);
        else if (table->name > node->table->name)
            node->right = insert(node->right, table);
        else
            return node; // duplicate table name, no insert

        updateHeight(node);
        int balance = getBalance(node);

        if (balance > 1 && table->name < node->left->table->name) return rightRotate(node);
        if (balance < -1 && table->name > node->right->table->name) return leftRotate(node);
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

    void listTables(TableNode* node) {
        if (!node) return;
        listTables(node->left);
        cout << node->table->name << endl;
        listTables(node->right);
    }

public:
    shared_ptr<Table> find(const string& name) {
        TableNode* node = find(root, name);
        return node ? node->table : nullptr;
    }
    void insert(shared_ptr<Table> table) {
        if (find(table->name)) {
            cout << "Error: Table '" << table->name << "' already exists.\n";
            return;
        }
        root = insert(root, table);
        cout << "Table '" << table->name << "' created successfully.\n";
    }

    void showTables() {
        listTables(root);
    }
};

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
void saveRow(ofstream& file, RowNode* rnode) {
    if (!rnode) return;
    saveRow(file, rnode->left);
    file << "ROW";
    for (const string& val : rnode->row->values)
        file << " " << val;
    file << "\n";
    saveRow(file, rnode->right);
}

void saveTable(ofstream& file, TableNode* node) {
    if (!node) return;
    saveTable(file, node->left);

    auto table = node->table;
    file << "TABLE " << table->name << "\n";
    file << "COLUMNS";
    for (size_t i = 0; i < table->columns.size(); ++i)
        file << " " << table->types[i] << " " << table->columns[i];
    file << "\n";

    saveRow(file, table->rows.root);

    saveTable(file, node->right);
}

void saveDatabase(TableAVL& db, const string& filename) {
    ofstream file(filename);
    if (!file) {
        cerr << "Error saving to file.\n";
        return;
    }

    saveTable(file, db.root);
    file.close();
}


void loadDatabase(TableAVL& db, const string& filename) {
    ifstream file(filename);
    if (!file) return;

    string line;
    shared_ptr<Table> currentTable = nullptr;
    while (getline(file, line)) {
        if (line.rfind("TABLE", 0) == 0) {
            istringstream ss(line);
            string tag, name;
            ss >> tag >> name;
            currentTable = make_shared<Table>(name, vector<string>(), vector<string>());
            db.insert(currentTable);
        } else if (line.rfind("COLUMNS", 0) == 0 && currentTable) {
            istringstream ss(line);
            string tag, type, name;
            ss >> tag;
            while (ss >> type >> name) {
                currentTable->types.push_back(type);
                currentTable->columns.push_back(name);
            }
        } else if (line.rfind("ROW", 0) == 0 && currentTable) {
            istringstream ss(line);
            string tag, value;
            ss >> tag;
            vector<string> values;
            while (ss >> value) values.push_back(value);
            currentTable->rows.insert(make_shared<Row>(values));
        }
    }
}

int main() {
    TableAVL db;
    const string dbFile = "test.db";

    // Load from file
    loadDatabase(db, dbFile);

    string line;
    cout << "Enter SQL-like commands (EXIT to quit):\n";
    while (true) {
        cout << ">> ";
        getline(cin, line);
        if (line == "EXIT") {
            saveDatabase(db, dbFile);  // Save to file
            break;
        }
        if (line.empty()) continue;

        string lowered = line;
        transform(lowered.begin(), lowered.end(), lowered.begin(), ::tolower);

        if (lowered.find("create table") == 0) {
            size_t nameStart = lowered.find("table") + 6;
            size_t nameEnd = lowered.find("(", nameStart);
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
            // bn ncout << "Table " << tableName << " created.\n";

        } else if (lowered == "show tables;") {
            db.showTables();

        } else if (lowered.find("insert into") == 0) {
            size_t intoPos = lowered.find("into") + 5;
            size_t valuesPos = lowered.find("values");
            string tablePart = line.substr(intoPos, valuesPos - intoPos);
            string tableName = tablePart.substr(0, tablePart.find("("));
            tableName.erase(remove_if(tableName.begin(), tableName.end(), ::isspace), tableName.end());

            string valuesStr = line.substr(line.find("(", valuesPos) + 1);
            valuesStr = valuesStr.substr(0, valuesStr.find(")"));
            vector<string> values = split(valuesStr, ',');

            auto table = db.find(tableName);
            if (!table) {
                cout << "Error: Table '" << tableName << "' not found.\n";
            } else if (values.size() != table->columns.size()) {
                cout << "Error: Column count mismatch.\n";
            }//id
            else {
                if (table->rows.insert(make_shared<Row>(values))) {
                    cout << "Row inserted into '" << tableName << "'.\n";
                } else {
                    cout << "Error: Duplicate row id '" << values[0] << "'.\n";
                }
            }

        } else if (lowered.find("select") == 0) {
            size_t fromPos = lowered.find("from");
            if (fromPos == string::npos) {
                cout << "Invalid select syntax.\n";
                continue;
            }
            string selectPart = line.substr(6, fromPos - 6);
            string tableName = line.substr(fromPos + 4);
            tableName.erase(remove_if(tableName.begin(), tableName.end(), ::isspace), tableName.end());
            if (tableName.back() == ';') tableName.pop_back();

            auto table = db.find(tableName);
            if (!table) {
                cout << "Error: Table '" << tableName << "' not found.\n";
                continue;
            } else {
                for (const string& col : table->columns) cout << col << "\t";
                cout << "\n-------------------------\n";
                table->rows.print();
            }

        } else {
            cout << "Unknown command.\n";
        }
    }

    return 0;
}
