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
//Delete
    RowNode* minValueNode(RowNode* node) {
        RowNode* current = node;
        while (current && current->left != nullptr)
            current = current->left;
        return current;
    }



    RowNode* deleteNode(RowNode* root, const string& key) {
        if (!root) return root;

        if (key < root->row->values[0])
            root->left = deleteNode(root->left, key);
        else if (key > root->row->values[0])
            root->right = deleteNode(root->right, key);
        else {
            // Node to delete found
            if (!root->left || !root->right) {
                RowNode* temp = root->left ? root->left : root->right;
                if (!temp) {
                    temp = root;
                    root = nullptr;
                } else {
                    *root = *temp;
                }
                delete temp;
            } else {
                RowNode* temp = minValueNode(root->right);
                root->row = temp->row;
                root->right = deleteNode(root->right, temp->row->values[0]);
            }
        }
        if (!root) return root;

        updateHeight(root);
        int balance = getBalance(root);

        // Balancing the tree
        if (balance > 1 && getBalance(root->left) >= 0)
            return rightRotate(root);

        if (balance > 1 && getBalance(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if (balance < -1 && getBalance(root->right) <= 0)
            return leftRotate(root);

        if (balance < -1 && getBalance(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }
//    bool deleteRow(const string& key) {
//        if (!exists(key)) return false;
//        root = deleteNode(root, key);
//        return true;
//    }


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


    bool deleteRow(const string& key) {
        if (!exists(key)) return false;
        root = deleteNode(root, key);
        return true;
    }


    bool updateRow(const string& key, const vector<string>& newValues) {
        RowNode* node = root;
        while (node) {
            if (key == node->row->values[0]) {
                node->row->values = newValues;
                return true;
            }
            if (key < node->row->values[0]) node = node->left;
            else node = node->right;
        }
        return false;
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
    cout << "Enter SQL-like commands (EXIT ):\n";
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

        } else if (lowered.find("delete from") == 0) {
            // DELETE FROM table WHERE id = value;
            size_t fromPos = lowered.find("from") + 5;
            size_t wherePos = lowered.find("where");
            if (wherePos == string::npos) {
                cout << "Invalid DELETE syntax. Use DELETE FROM table WHERE id = value;\n";
                continue;
            }
            string tableName = line.substr(fromPos, wherePos - fromPos);
            tableName.erase(remove_if(tableName.begin(), tableName.end(), ::isspace), tableName.end());

            string condition = line.substr(wherePos + 5);
            size_t eqPos = condition.find('=');
            if (eqPos == string::npos) {
                cout << "Invalid DELETE condition syntax.\n";
                continue;
            }
            string key = condition.substr(eqPos + 1);
            key.erase(remove_if(key.begin(), key.end(), [](char c){ return isspace(c) || c == ';'; }), key.end());

            auto table = db.find(tableName);
            if (!table) {
                cout << "Error: Table '" << tableName << "' not found.\n";
            } else {
                if (table->rows.deleteRow(key)) {
                    cout << "Row with id '" << key << "' deleted from '" << tableName << "'.\n";
                } else {
                    cout << "Error: Row with id '" << key << "' not found.\n";
                }
            }
        }
        else if (lowered.find("update") == 0) {
            // UPDATE table SET col1 = val1, col2 = val2 WHERE id = value;
            size_t updatePos = lowered.find("update") + 6;
            size_t setPos = lowered.find("set");
            size_t wherePos = lowered.find("where");
            if (setPos == string::npos || wherePos == string::npos || setPos < updatePos || wherePos < setPos) {
                cout << "Invalid UPDATE syntax.\n";
                continue;
            }
            string tableName = line.substr(updatePos, setPos - updatePos);
            tableName.erase(remove_if(tableName.begin(), tableName.end(), ::isspace), tableName.end());

            string setPart = line.substr(setPos + 3, wherePos - (setPos + 3));
            string wherePart = line.substr(wherePos + 5);
            size_t eqPos = wherePart.find('=');
            if (eqPos == string::npos) {
                cout << "Invalid UPDATE WHERE clause.\n";
                continue;
            }
            string key = wherePart.substr(eqPos + 1);
            key.erase(remove_if(key.begin(), key.end(), [](char c){ return isspace(c) || c == ';'; }), key.end());

            auto table = db.find(tableName);
            if (!table) {
                cout << "Error: Table '" << tableName << "' not found.\n";
                continue;
            }

            // Parse set clause: col1=val1, col2=val2,...
            vector<string> newValues = vector<string>(table->columns.size());
            bool error = false;

            // Initialize with old values
            RowNode* node = table->rows.root;
            // find existing row values by key
            shared_ptr<Row> oldRow = nullptr;
            // search row by key (reusing code)
            function<shared_ptr<Row>(RowNode*, const string&)> findRow = [&](RowNode* n, const string& k) -> shared_ptr<Row> {
                if (!n) return nullptr;
                if (k == n->row->values[0]) return n->row;
                if (k < n->row->values[0]) return findRow(n->left, k);
                return findRow(n->right, k);
            };
//            shared_ptr<Row> findRow(RowNode* node, const string& key) {
//    if (!node) return nullptr;
//
//    if (key == node->row->values[0])
//        return node->row;
//    else if (key < node->row->values[0])
//        return findRow(node->left, key);
//    else
//        return findRow(node->right, key);
//}
            oldRow = findRow(table->rows.root, key);
            if (!oldRow) {
                cout << "Error: Row with id '" << key << "' not found.\n";
                continue;
            }
            newValues = oldRow->values; // copy old values

            vector<string> assignments = split(setPart, ',');
            for (const auto& assign : assignments) {
                size_t eqPos2 = assign.find('=');
                if (eqPos2 == string::npos) {
                    cout << "Invalid assignment in SET clause: " << assign << endl;
                    error = true;
                    break;
                }
                string col = assign.substr(0, eqPos2);
                string val = assign.substr(eqPos2 + 1);
                col.erase(remove_if(col.begin(), col.end(), ::isspace), col.end());
                val.erase(remove_if(val.begin(), val.end(), ::isspace), val.end());

                // find column index
                auto it = find(table->columns.begin(), table->columns.end(), col);
                if (it == table->columns.end()) {
                    cout << "Column '" << col << "' not found.\n";
                    error = true;
                    break;
                }
                size_t idx = distance(table->columns.begin(), it);
                newValues[idx] = val;
            }

            if (error) continue;

            if (table->rows.updateRow(key, newValues)) {
                cout << "Row with id '" << key << "' updated in '" << tableName << "'.\n";
            } else {
                cout << "Error updating row.\n";
            }
        }


        else {
            cout << "Unknown command.\n";
        }
    }

    return 0;
}
