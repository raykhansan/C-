#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct Movie {
    string id;
    string title;
    Movie* left;
    Movie* right;
    int height;

    Movie(string i, string t) : id(i), title(t), left(nullptr), right(nullptr), height(1) {}
};

struct GenreNode {
    string name;
    Movie* movies;
    GenreNode* left;
    GenreNode* right;
    int height;

    GenreNode(string n) : name(n), movies(nullptr), left(nullptr), right(nullptr), height(1) {}
};

int height(Movie* node) {
    return node ? node->height : 0;
}

int getBalance(Movie* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

Movie* rightRotate(Movie* y) {
    Movie* x = y->left;
    Movie* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height =1+ max(height(y->left), height(y->right)) ;
    x->height = 1+max(height(x->left), height(x->right));
    return x;
}

Movie* leftRotate(Movie* x) {
    Movie* y = x->right;
    Movie* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = 1+max(height(x->left), height(x->right)) ;
    y->height = 1+max(height(y->left), height(y->right)) ;
    return y;
}

Movie* insertMovie(Movie* root,const string& id,const string& title) {
    if (!root)
        return new Movie(id, title);
    if (id < root->id)
        root->left = insertMovie(root->left, id, title);
    else if (id > root->id)
        root->right = insertMovie(root->right, id, title);
    else return root;

    root->height = 1+max(height(root->left), height(root->right)) ;
    int balance = getBalance(root);

    if (balance > 1 && id < root->left->id)
        return rightRotate(root);
    if (balance < -1 && id > root->right->id)
        return leftRotate(root);
    if (balance > 1 && id > root->left->id) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && id < root->right->id) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Movie* minValueNode(Movie* node) {
    Movie* current = node;
    while (current && current->left) {
        current = current->left;
    }
    return current;
}

Movie* deleteMovie(Movie* root,const string& id) {
    if (!root)
        return root;
    if (id < root->id)
        root->left = deleteMovie(root->left, id);
    else if(id > root->id)
        root->right = deleteMovie(root->right, id);
    else {
        if (!root->left || !root->right) {
           // Movie* temp = root->left ? root->left : root->right;
           Movie* temp;
           if(root->left!= nullptr){
               temp=root->left;
           }
           else temp=root->right;
            delete root;
            return temp;
        } else {
            Movie* temp = minValueNode(root->right);
            root->id = temp->id;
            root->title = temp->title;
            root->right = deleteMovie(root->right, temp->id);
        }
    }

    root->height = 1+max(height(root->left), height(root->right)) ;
    int balance = getBalance(root);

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
Movie* searchMovie(Movie* root,const string& id) {
    if (!root || root->id == id)
        return root;
    if (id < root->id)
        return searchMovie(root->left, id);
    return searchMovie(root->right, id);
}

void updateMovie(Movie* root,const string& id,const string& newTitle) {
    Movie* found = searchMovie(root, id);
    if (found){
        found->title = newTitle;
    cout << "Movie updated successfully.\n";
    }
    else
        cout << "Movie not found.\n";
}

void displayMovies(Movie* root) {
    if (!root)
        return;
    displayMovies(root->left);
    cout << "  ID: " << root->id << " | Title: " << root->title << endl;
    displayMovies(root->right);
}

int getHeight(GenreNode* node) {
    if (node == nullptr)
        return 0;
    else
        return node->height;
}
void updateHeight(GenreNode* node) {
    if (node)
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
}

int getBalance(GenreNode* node){
    if(node== nullptr)
        return 0;
    int leftHeight= getHeight(node->left);
    int rightHeight= getHeight(node->right);
    return leftHeight-rightHeight;
}

GenreNode* rightRotate(GenreNode* y) {
    GenreNode* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

GenreNode* leftRotate(GenreNode* x) {
    GenreNode* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

GenreNode* insertGenre(GenreNode* root,const string& name) {
    if (!root)
        return new GenreNode(name);
    if (name< root->name)
        root->left = insertGenre(root->left, name);
    else if (name > root->name)
        root->right = insertGenre(root->right, name);
    else
    return root;
    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1 && name < root->left->name)
        return rightRotate(root);
    if (balance < -1 && name > root->right->name)
        return leftRotate(root);
    if (balance > 1 && name > root->left->name) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && name< root->right->name) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}
GenreNode* findGenre(GenreNode* root,const string& name) {
    if (!root || root->name == name)
        return root;
    if (name < root->name)
        return findGenre(root->left, name);
    return findGenre(root->right, name);
}

void displayGenreMovies(GenreNode* root) {
    if (!root)
        return;
    displayGenreMovies(root->left);
    cout << "\nGenre: " << root->name << endl;
    displayMovies(root->movies);
    displayGenreMovies(root->right);
}

string getGenreByChoice(int choice) {
    switch (choice) {
        case 1: return "Action";
        case 2: return "Comedy";
        case 3: return "Horror";
        default: return "";
    }
}

char getGenreInitial(string genre) {
    if (genre == "Action") return 'a';
    if (genre == "Comedy") return 'c';
    if (genre == "Horror") return 'h';
    return 'x';
}

void add(GenreNode* root) {
    cout << " 1. Action\n2. Comedy\n3. Horror\nChoose a genre number: ";
    int choice;
    cin >> choice;
    string genre = getGenreByChoice(choice);
    if (genre.empty()) {
        cout << "Invalid genre.\n";
        return;
    }
    GenreNode* genreNode = findGenre(root, genre);
    int idNum;
    cout << " Enter movie ID (number only): ";
    cin >> idNum;
    cin.ignore();
    string id = string(1, getGenreInitial(genre)) + to_string(idNum);

    if (searchMovie(genreNode->movies, id)) {
        cout << "Error: Movie ID already exists.\n";
        return;
    }

    string title;
    cout << " Enter movie title: ";
    getline(cin, title);
    // insertMovie(genreNode->movies, id, title);
   genreNode->movies = insertMovie(genreNode->movies, id, title);
    cout << " Movie added successfully with ID: " << id << endl;
}

void del(GenreNode* root) {
    cout << " 1. Action\n2. Comedy\n3. Horror\nChoose a genre number: ";
    int choice;
    cin >> choice;
    string genre = getGenreByChoice(choice);
    if (genre.empty()) {
        cout << "Invalid genre.\n";
        return;
    }
    GenreNode* genreNode = findGenre(root, genre);
    string id;
    cout << " Enter movie ID to delete: ";
    cin >> id;
    if (!searchMovie(genreNode->movies, id)) {
        cout << "Movie not found with ID: " << id << endl;
        return;
    }
    genreNode->movies = deleteMovie(genreNode->movies, id);
    cout << "Movie with ID " << id << " deleted successfully.\n";
}

void search(GenreNode* root) {
    cout << " 1. Action\n2. Comedy\n3. Horror\nChoose a genre number: ";
    int choice;
    cin >> choice;
    string genre = getGenreByChoice(choice);
    if (genre.empty()) {
        cout << "Invalid genre.\n";
        return;
    }
    GenreNode* genreNode = findGenre(root, genre);
    string id;
    cout << " Enter movie ID to search: ";
    cin >> id;
    Movie* result = searchMovie(genreNode->movies, id);
    if (result)
        cout << " Found: ID = " << result->id << ", Title = " << result->title << endl;
    else
        cout << " Movie not found.\n";
}

void update(GenreNode* root) {
    cout << " 1. Action\n2. Comedy\n3. Horror\nChoose a genre number: ";
    int choice;
    cin >> choice;
    string genre = getGenreByChoice(choice);
    if (genre.empty()) {
        cout << "Invalid genre.\n";
        return;
    }
    GenreNode* genreNode = findGenre(root, genre);
    string id;
    cin.ignore();
    cout << " Enter movie ID to update: ";
    getline(cin, id);
    Movie* found = searchMovie(genreNode->movies, id);
    if (!found) {
        cout << "Movie not found.\n";
        return;
    }

    string newTitle;
    cout << " Enter new title: ";
    getline(cin, newTitle);
   updateMovie(genreNode->movies, id, newTitle);
   // found->title = newTitle;
    //cout << "Movie updated successfully.\n";
}

void saveMoviesToFile(Movie* root, ofstream& out) {
    if (!root)
        return;
    saveMoviesToFile(root->left, out);
    out << root->id << "|" << root->title << endl;
    saveMoviesToFile(root->right, out);
}
void saveToFile(GenreNode* root, ofstream& out) {
    if (!root)
        return;
    saveToFile(root->left, out);
    out << "#" << root->name << endl;
    saveMoviesToFile(root->movies, out);
    saveToFile(root->right, out);
}
void loadFromFile(GenreNode* root,  const string filename) {
    ifstream in(filename);
    if (!in) {
        cout << "No save file found.\n";
        return;
    }
    string line, currentGenre;
    while (getline(in, line)) {
        if (line[0] == '#') {
            currentGenre = line.substr(1);
        } else {
            size_t sep = line.find('|');
            if (sep != string::npos) {
                string id = line.substr(0, sep);
                string title = line.substr(sep + 1);
                GenreNode* genreNode = findGenre(root, currentGenre);
                genreNode->movies = insertMovie(genreNode->movies, id, title);
            }
        }
    }
    in.close();
}

int main() {
    GenreNode* root = nullptr;
    root = insertGenre(root, "Action");
    root = insertGenre(root, "Comedy");
    root = insertGenre(root, "Horror");

    loadFromFile(root, "movies.txt");

    int choice;
    do {
        cout << "\n***Movie Store Menu***\n";
        cout << "1. Add Movie\n2. Delete Movie\n3. Search Movie\n4. Update Movie\n5. Display Store\n6. Save & Exit\nEnter choice: ";
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore();
            cout << "Invalid input.\n";
            continue;
        }

        switch (choice) {
            case 1: add(root);
            break;
            case 2: del(root);
            break;
            case 3: search(root);
            break;
            case 4: update(root);
            break;
            case 5: displayGenreMovies(root);
            break;
            case 6: {
                ofstream out("movies.txt");
                saveToFile(root, out);
                out.close();
                cout << "Data saved. Exiting...\n";
                break;
            }
            default: cout << "Invalid option.\n";
        }
    } while (choice != 6);

    return 0;
}
