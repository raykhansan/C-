#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <functional>
#include <unordered_map>
using namespace std;

struct Row {
    int id;
    unordered_map<string, string> data;
};

struct Node {
    Row data;
    Node* left = nullptr;
    Node* right = nullptr;
    int height = 1;
};

int getHeight(Node* node) {
    return node ? node->height : 0;
}

int getBalance(Node* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

void updateHeight(Node* node) {
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
}

Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* insert(Node* node, Row row) {
    if (!node) {
        Node* newNode = new Node;
        newNode->data = row;
        return newNode;
    }
    if (row.id < node->data.id) node->left = insert(node->left, row);
    else if (row.id > node->data.id) node->right = insert(node->right, row);
    else return node;

    updateHeight(node);
    int balance = getBalance(node);

    if (balance > 1 && row.id < node->left->data.id) return rotateRight(node);
    if (balance < -1 && row.id > node->right->data.id) return rotateLeft(node);
    if (balance > 1 && row.id > node->left->data.id) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && row.id < node->right->data.id) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

Node* find(Node* root, int id) {
    if (!root || root->data.id == id) return root;
    if (id < root->data.id) return find(root->left, id);
    return find(root->right, id);
}

Node* minValueNode(Node* node) {
    Node* current = node;
    while (current->left) current = current->left;
    return current;
}

Node* deleteNode(Node* root, int id) {
    if (!root) return root;
    if (id < root->data.id) root->left = deleteNode(root->left, id);
    else if (id > root->data.id) root->right = deleteNode(root->right, id);
    else {
        if (!root->left || !root->right) {
            Node* temp = root->left ? root->left : root->right;
            delete root;
            return temp;
        } else {
            Node* temp = minValueNode(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data.id);
        }
    }
    updateHeight(root);
    int balance = getBalance(root);
    if (balance > 1 && getBalance(root->left) >= 0) return rotateRight(root);
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0) return rotateLeft(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
    return root;
}

void inorder(Node* node, function<void(const Row&)> callback) {
    if (!node) return;
    inorder(node->left, callback);
    callback(node->data);
    inorder(node->right, callback);
}

map<string, vector<pair<string, string>>> schemas;

void saveToFile(Node* root, ofstream& file, const string& table) {
    if (!root) return;
    saveToFile(root->left, file, table);
    file << "DATA|" << table << "|" << root->data.id;
    for (auto& col : schemas[table]) {
        if (col.first != "id") {
            file << "|" << root->data.data.at(col.first);
        }
    }
    file << "\n";
    saveToFile(root->right, file, table);
}

void saveSchemaToFile(ofstream& file) {
    for (const auto& [tableName, schema] : schemas) {
        file << "SCHEMA|" << tableName;
        for (const auto& [colName, colType] : schema) {
            file << "|" << colName << ":" << colType;
        }
        file << "\n";
    }
}

map<string, Node*> loadFromFile(const string& filename, map<string, int>& autoIds) {
    ifstream file(filename);
    map<string, Node*> trees;
    string line;

    if (!file.is_open()) {
        cout << "Could not open file: " << filename << "\n";
        return trees;
    }

    schemas.clear();

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string type;
        getline(ss, type, '|');

        if (type == "SCHEMA") {
            string tableName;
            getline(ss, tableName, '|');
            vector<pair<string, string>> cols;

            string colDef;
            while (getline(ss, colDef, '|')) {
                size_t colonPos = colDef.find(':');
                if (colonPos != string::npos) {
                    string colName = colDef.substr(0, colonPos);
                    string colType = colDef.substr(colonPos + 1);
                    cols.push_back({colName, colType});
                }
            }
            schemas[tableName] = cols;
            trees[tableName] = nullptr;
            autoIds[tableName] = 1;
        }
        else if (type == "DATA") {
            string tableName;
            getline(ss, tableName, '|');

            if (schemas.find(tableName) == schemas.end()) {
                cout << "Warning: Found data for unknown table: " << tableName << "\n";
                continue;
            }

            string idStr;
            getline(ss, idStr, '|');
            Row row;
            row.id = stoi(idStr);

            size_t colIndex = 1;
            for (const auto& col : schemas[tableName]) {
                if (col.first != "id") {
                    string val;
                    if (getline(ss, val, '|')) {
                        row.data[col.first] = val;
                    } else {
                        row.data[col.first] = "";
                    }
                }
            }

            trees[tableName] = insert(trees[tableName], row);
            autoIds[tableName] = max(autoIds[tableName], row.id + 1);
        }
    }

    file.close();
    return trees;
}

void saveAllData(const string& filename, const map<string, Node*>& tables) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file for writing: " << filename << "\n";
        return;
    }

    saveSchemaToFile(file);

    for (const auto& [table, root] : tables) {
        saveToFile(root, file, table);
    }

    file.close();
}

int main(int argc, char* argv[]) {
//    if (argc < 2) {
//        cout << "Usage: " << argv[0] << " <mydata.txt>\n";
//        return 1;
//    }
//
  string filename = argv[1];

    map<string, Node*> tables;
    map<string, int> autoIncrementIds;

    ifstream checkFile(filename);
    if (checkFile.good()) {
        checkFile.close();
        cout << "Found existing database file: " << filename << "\n";
        cout << "Loading existing data...\n";
        tables = loadFromFile(filename, autoIncrementIds);
        cout << "Loaded " << tables.size() << " tables from " << filename << "\n";
    } else {
        cout << "Starting with new database. File will be created: " << filename << "\n";
    }

    string input;
    cout << "Enter SQL-like commands (type EXIT to quit):\n";

    while (true) {
        cout << ">> ";
        getline(cin, input);
        if (input == "EXIT") {
            cout << "Saving data before exit...\n";
            saveAllData(filename, tables);
            cout << "Data saved to " << filename << ". Goodbye!\n";
            break;
        }

        if (input.rfind("CREATE TABLE", 0) == 0) {
            size_t nameStart = 13;
            size_t parenStart = input.find('(', nameStart);
            if (parenStart == string::npos) {
                cout << "Invalid syntax.\n";
                continue;
            }

            string table = input.substr(nameStart, parenStart - nameStart);
            table.erase(remove_if(table.begin(), table.end(), ::isspace), table.end());

            size_t parenEnd = input.find(')', parenStart);
            if (parenEnd == string::npos) {
                cout << "Missing closing parenthesis.\n";
                continue;
            }

            string columnDefs = input.substr(parenStart + 1, parenEnd - parenStart - 1);
            stringstream ss(columnDefs);
            string column;
            vector<pair<string, string>> cols;

            while (getline(ss, column, ',')) {

                column.erase(column.begin(), find_if(column.begin(), column.end(), [](int ch) {
                    return !isspace(ch);
                }));
                column.erase(find_if(column.rbegin(), column.rend(), [](int ch) {
                    return !isspace(ch);
                }).base(), column.end());

                size_t spacePos = column.find(' ');
                if (spacePos == string::npos) {
                    cout << "Invalid" << column << "\n";
                    continue;
                }

                string colName = column.substr(0, spacePos);
                string colType = column.substr(spacePos + 1);
                cols.push_back({colName, colType});
            }

            cols.insert(cols.begin(), {"id", "INT (auto-increment)"});
            schemas[table] = cols;
            tables[table] = nullptr;
            autoIncrementIds[table] = 1;
            cout << "Table '" << table << "' created with " << cols.size() << " columns.\n";
        }

        else if (input.rfind("INSERT INTO", 0) == 0) {
            size_t tStart = 12;
            size_t tEnd = input.find(" VALUES");
            if (tEnd == string::npos) {
                cout << "Invalid INSERT syntax.\n";
                continue;
            }

            string table = input.substr(tStart, tEnd - tStart);
            table.erase(remove(table.begin(), table.end(), ' '), table.end());

            size_t l1 = input.find('(', tEnd);
            size_t l2 = input.find(')', l1);
            if (l1 == string::npos || l2 == string::npos) {
                cout << "Invalid value list.\n";
                continue;
            }

            string valuesStr = input.substr(l1 + 1, l2 - l1 - 1);
            vector<string> values;
            stringstream ss(valuesStr);
            string val;
            while (getline(ss, val, ',')) {
                val.erase(remove(val.begin(), val.end(), '\''), val.end());
                val.erase(remove_if(val.begin(), val.end(), ::isspace), val.end());
                values.push_back(val);
            }

            if (schemas.find(table) == schemas.end()) {
                cout << "Table '" << table << "' does not exist.\n";
                continue;
            }

            const auto& schema = schemas[table];
            if (values.size() != schema.size() - 1) {
                cout << "Column count mismatch for table '" << table << "'.\n";
                continue;
            }

            Row row;
            row.id = autoIncrementIds[table]++;

            for (size_t i = 1; i < schema.size(); ++i) {
                row.data[schema[i].first] = values[i - 1];
            }

            tables[table] = insert(tables[table], row);
            cout << "Inserted into '" << table << "'.\n";
        }

        else if (input.rfind("SELECT * FROM", 0) == 0) {
            size_t wherePos = input.find("WHERE");
            string table;

            if (wherePos != string::npos) {
                table = input.substr(14, wherePos - 14);
                table.erase(remove(table.begin(), table.end(), ' '), table.end());
                size_t idPos = input.find("id=", wherePos);
                if (idPos != string::npos) {
                    int id = stoi(input.substr(idPos + 3));
                    Node* node = find(tables[table], id);
                    if (node) {
                        const auto& schema = schemas[table];

                        cout << left << setw(10) << "id" << "| ";
                        for (size_t i = 1; i < schema.size(); ++i)
                            cout << setw(20) << schema[i].first << "| ";
                        cout << "\n";

                        cout << string(10 + 22 * (schema.size() - 1), '-') << "\n";

                        cout << left << setw(10) << node->data.id << "| ";
                        for (size_t i = 1; i < schema.size(); ++i)
                            cout << setw(20) << node->data.data.at(schema[i].first) << "| ";
                        cout << "\n";
                    } else {
                        cout << "Record not found.\n";
                    }
                }
            }

            else {
                table = input.substr(14);
                table.erase(remove(table.begin(), table.end(), ';'), table.end());
                table.erase(remove(table.begin(), table.end(), ' '), table.end());

                if (tables.find(table) != tables.end()) {
                    const auto& schema = schemas[table];

                    cout << left << setw(10) << "id" << "| ";
                    for (size_t i = 1; i < schema.size(); ++i)
                        cout << setw(20) << schema[i].first << "| ";
                    cout << "\n";
                    cout << string(10 + 22 * (schema.size() - 1), '-') << "\n";

                    auto printRow = [&](const Row& row) {
                        cout << left << setw(10) << row.id << "| ";
                        for (size_t i = 1; i < schema.size(); ++i)
                            cout << setw(20) << row.data.at(schema[i].first) << "| ";
                        cout << "\n";
                    };

                    inorder(tables[table], printRow);
                } else {
                    cout << "Table not found.\n";
                }
            }
        }

        else if (input.rfind("DELETE FROM", 0) == 0) {
            size_t wherePos = input.find("WHERE");
            if (wherePos == string::npos) {
                cout << "Invalid DELETE syntax. Use: DELETE FROM table WHERE id=number;\n";
                continue;
            }


            string table = input.substr(12, wherePos - 12);
            table.erase(remove_if(table.begin(), table.end(), ::isspace), table.end());

            if (tables.find(table) == tables.end()) {
                cout << "Table '" << table << "' does not exist.\n";
                continue;
            }
            size_t idPos = input.find("id=", wherePos);
            if (idPos != string::npos) {
                int id = stoi(input.substr(idPos + 3));
                Node* node = find(tables[table], id);
                if (node) {
                    tables[table] = deleteNode(tables[table], id);
                    cout << "Deleted record with ID " << id << " from '" << table << "'.\n";
                } else {
                    cout << "Record with ID " << id << " not found in '" << table << "'.\n";
                }
            } else {
                cout << "Invalid condition. Only 'id=...' is supported.\n";
            }
        }

        else if (input.rfind("UPDATE", 0) == 0) {
            size_t setPos = input.find("SET");
            size_t wherePos = input.find("WHERE");

            if (setPos == string::npos || wherePos == string::npos) {
                cout << "Invalid UPDATE syntax. Use: UPDATE table SET column=value WHERE id=number;\n";
                continue;
            }
            string table = input.substr(6, setPos - 6);
            table.erase(remove_if(table.begin(), table.end(), ::isspace), table.end());

            if (schemas.find(table) == schemas.end()) {
                cout << "Table '" << table << "' does not exist.\n";
                continue;
            }
            string setPart = input.substr(setPos + 3, wherePos - (setPos + 3));
            size_t eqPos = setPart.find('=');
            if (eqPos == string::npos) {
                cout << "Invalid SET clause.\n";
                continue;
            }

            string col = setPart.substr(0, eqPos);
            string val = setPart.substr(eqPos + 1);
            col.erase(remove_if(col.begin(), col.end(), ::isspace), col.end());
            val.erase(remove(val.begin(), val.end(), '\''), val.end());
            val.erase(remove_if(val.begin(), val.end(), ::isspace), val.end());


            bool foundCol = false;
            for (const auto& c : schemas[table]) {
                if (c.first == col) {
                    foundCol = true;
                    break;
                }
            }
            if (!foundCol) {
                cout << "Column '" << col << "' does not exist in table '" << table << "'.\n";
                continue;
            }

            size_t idPos = input.find("id=", wherePos);
            if (idPos == string::npos) {
                cout << "Missing WHERE condition with id.\n";
                continue;
            }

            int id = stoi(input.substr(idPos + 3));
            Node* node = find(tables[table], id);
            if (!node) {
                cout << "Record with ID " << id << " not found.\n";
                continue;
            }

            node->data.data[col] = val;
            cout << "Updated record with ID " << id << " in '" << table << "'.\n";
        }

        else if (input == "SHOW TABLES;" || input == "SHOW TABLES") {
            if (tables.empty()) {
                cout << "No tables found.\n";
            } else {
                for (const auto& [table, root] : tables) {
                    cout << "Table: " << table << "\n";

                    for (const auto& col : schemas[table]) {
                        cout << setw(15) << left << col.first;
                    }
                    cout << "\n" << string(schemas[table].size() * 15, '-') << "\n";


                    inorder(root, [&](const Row& row) {
                        for (const auto& col : schemas[table]) {
                            string value = (col.first == "id") ? to_string(row.id) : row.data.at(col.first);
                            cout << setw(15) << left << value;
                        }
                        cout << "\n";
                    });
                    cout << endl;
                }
            }
        }

        else if (input == "SAVE;") {
            saveAllData("mydata.txt", tables);
            cout << "Data saved to " << "mydata.txt"<< "\n";
        }

        else if (input == "LOAD;") {
            tables = loadFromFile("mydata.txt", autoIncrementIds);
            cout << "Data loaded from " << filename << "\n";
        }

        else {
            cout << "Unknown command.\n";
        }
    }

    return 0;
}