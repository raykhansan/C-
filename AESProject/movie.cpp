#include "iostream"
#include "string"
#include "algorithm"
#include <fstream>
#include "sstream"

using namespace std;

//Movie
struct Movie {
    int id;
    string title;
};

struct MovieNode {
    Movie data;
    MovieNode* left;
    MovieNode* right;
    int height;

    MovieNode(Movie m) {
        data = m;
        left = right = nullptr;
        height = 1;
    }
};


// AVL tree for genres
struct GenreNode {
    string genreName;
    GenreNode* left;
    GenreNode* right;
    int height;
    MovieNode* movieRoot;
    GenreNode(string name) {
        genreName = name;
        left = right = nullptr;
        movieRoot = nullptr;
        height = 1;
    }
};
//Movie AVL Utilities
int height(MovieNode* node) {
    return node ? node->height : 0;
}

int getBalance(MovieNode* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

void updateHeight(MovieNode* node) {
    node->height = 1 + max(height(node->left), height(node->right));
}


MovieNode* leftRotate(MovieNode* x) {
    MovieNode* y = x->right;
    MovieNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    return y;
}

MovieNode* rightRotate(MovieNode* y) {
    MovieNode* x = y->left;
    MovieNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);

    return x;
}
MovieNode* insertMovie(MovieNode* root, Movie m) {

    if (!root) return new MovieNode(m);

    if (m.id < root->data.id)
        root->left = insertMovie(root->left, m);
    else if (m.id > root->data.id)
        root->right = insertMovie(root->right, m);
    else return root;  // duplicate id

    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1 && m.id < root->left->data.id)
        return rightRotate(root);
    if (balance < -1 && m.id > root->right->data.id)
        return leftRotate(root);
    if (balance > 1 && m.id > root->left->data.id) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && m.id < root->right->data.id) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}


//bool updateMovie(MovieNode* root, int id, string newTitle) {
//    if (!root) return false;
//    if (id == root->data.id) {
//        root->data.title = newTitle;
//        return true;
//    }
//    if (id < root->data.id)
//        return updateMovie(root->left, id, newTitle);
//    else
//        return updateMovie(root->right, id, newTitle);
//}



MovieNode* minValueNode(MovieNode* node) {
    MovieNode* current = node;
    while ( current->left)
        current = current->left;
    return current;
}



MovieNode* deleteMovie(MovieNode* root, int id) {
    if (!root) return root;
    if (id < root->data.id)
        root->left = deleteMovie(root->left, id);
    else if (id > root->data.id)
        root->right = deleteMovie(root->right, id);


    else {
        if (!root->left || !root->right) {
            MovieNode* temp = root->left ? root->left : root->right;
            delete root;
            return temp;
        }
        MovieNode* temp = minValueNode(root->right);
        root->data = temp->data;
        root->right = deleteMovie(root->right, temp->data.id);
    }

    updateHeight(root);
    int balance = getBalance(root);
//Left-Left (LL) Case Right Rotation.
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);


    //LR
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    //Right-Right(RR) Case Left Rotation.

    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}



MovieNode* searchMovieByTitle(MovieNode* root, const string& title) {
    if (!root) return nullptr;

    if (root->data.title == title)
        return root;

    MovieNode* leftResult = searchMovieByTitle(root->left, title);
    if (leftResult) return leftResult;

    return searchMovieByTitle(root->right, title);


}


void updateMovie(MovieNode* root, const string& oldTitle, const string& newTitle) {
    MovieNode* found = searchMovieByTitle(root, oldTitle);

    if (found) {
        found->data.title = newTitle;
        cout << "Movie updated successfully.\n";
    } else {
        cout << "Movie not found.\n";
    }
}



void displayMovies(MovieNode* root) {
    if (!root) return;
    displayMovies(root->left);
    cout << "[" << root->data.id << "] " << root->data.title << "\n";

    displayMovies(root->right);
}



// Genre AVL Functions
int height(GenreNode* node) {
    return node ? node->height : 0;
}

int getBalance(GenreNode* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

void updateHeight(GenreNode* node) {
    node->height = 1 + max(height(node->left), height(node->right));
}

GenreNode* leftRotate(GenreNode* x) {
    GenreNode* y = x->right;
    GenreNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    return y;
}

GenreNode* rightRotate(GenreNode* y) {
    GenreNode* x = y->left;
    GenreNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);

    return x;
}

GenreNode* insertGenre(GenreNode* root, string genreName) {
    if (!root) return new GenreNode(genreName);
    if (genreName < root->genreName)
        root->left = insertGenre(root->left, genreName);
    else if (genreName > root->genreName)
        root->right = insertGenre(root->right, genreName);
    else return root;

    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1 && genreName < root->left->genreName)
        return rightRotate(root);

    if (balance < -1 && genreName > root->right->genreName)
        return leftRotate(root);
    if (balance > 1 && genreName > root->left->genreName) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && genreName < root->right->genreName) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

GenreNode* findGenre(GenreNode* root, string genreName) {
    if (!root || root->genreName == genreName) return root;
    if (genreName < root->genreName)
        return findGenre(root->left, genreName);
    else
        return findGenre(root->right, genreName);
}


void displayStore(GenreNode* root) {
    if (!root) return;
    displayStore(root->left);
    cout << "\nGenre: " << root->genreName << "\n";
    displayMovies(root->movieRoot);
    displayStore(root->right);
}

void addMovie(GenreNode*& genreRoot, int& animeId, int& kdramaId, int& scienceId) {

    string genre, title;
    cout << "Enter genre (Anime/Kdrama/Science): ";
    getline(cin, genre);

    GenreNode* genreNode = findGenre(genreRoot, genre);
    if (!genreNode) {
        cout << "Genre not found.\n";
        return;
    }

    int id;
    if (genre == "Anime") {
        if (animeId > 100) {
            cout << "No more Anime IDs available.\n";
            return;
        }
        id = animeId++;
    } else if (genre == "Kdrama") {
        if (kdramaId > 100) {
            cout << "No more Kdrama IDs available.\n";
            return;
        }
        id = kdramaId++;
    } else if (genre == "Science") {
        if (scienceId > 100) {
            cout << "No more Science IDs available.\n";
            return;
        }
        id = scienceId++;
    } else {
        cout << "Invalid genre.\n";
        return;
    }

    cout << "Enter movie title: ";
    getline(cin, title);

    genreNode->movieRoot = insertMovie(genreNode->movieRoot, {id, title});
    cout << "Movie added successfully with ID: " << id << "\n";
}

void userUpdate(GenreNode* genreRoot) {
    string genre, oldTitle, newTitle;

    cout << "Enter genre (Anime/Kdrama/Science): ";
    getline(cin, genre);

    GenreNode* genreNode = findGenre(genreRoot, genre);
    if (!genreNode) {
        cout << "Genre not found.\n";
        return;
    }

    cout << "Enter old title: ";
    getline(cin, oldTitle);
    cout << "Enter new title: ";
    getline(cin, newTitle);
    updateMovie(genreNode->movieRoot, oldTitle, newTitle);
}





void userDelete(GenreNode* genreRoot) {
    string genre;
    cout << "Enter genre (Anime/Kdrama/Science): ";
    getline(cin, genre);

    GenreNode* genreNode = findGenre(genreRoot, genre);
    if (!genreNode) {
        cout << "Genre not found.\n";
        return;
    }

    int id;
    cout << "Enter movie id to delete: ";
    cin >> id;
    cin.ignore();  // clear newline character

    genreNode->movieRoot = deleteMovie(genreNode->movieRoot, id);
    cout << "Movie deleted if found.\n";
}


void userSearch(GenreNode* genreRoot) {
    string genre, title;
    cout << "Enter genre (Anime/Kdrama/Science): ";
    getline(cin, genre);

    GenreNode* genreNode = findGenre(genreRoot, genre);
    if (!genreNode) {
        cout << "Genre not found.\n";
        return;
    }

    cout << "Enter movie title to search: ";
    getline(cin, title);

    MovieNode* found = searchMovieByTitle(genreNode->movieRoot, title);
    if (found) {
        cout << "Found Movie - ID: " << found->data.id << ", Title: " << found->data.title << "\n";

    } else {
        cout << "Movie not found.\n";
    }
}


void saveMoviesToFile(MovieNode* root, const string& genre, ofstream& outFile) {
    if (!root) return;
    saveMoviesToFile(root->left, genre, outFile);
    outFile << genre << "," << root->data.id << ","<< root->data.title << "\n";
    saveMoviesToFile(root->right, genre, outFile);
}


void traverseAndSave(GenreNode* node, ofstream& outFile) {
    if (!node) return;
    traverseAndSave(node->left, outFile);
    saveMoviesToFile(node->movieRoot, node->genreName, outFile);
    traverseAndSave(node->right, outFile);
}

void saveStoreToFile(GenreNode* root, const string& filename) {
    ofstream outFile(filename);  // Use parameter
    if (!outFile) {
        cout << "Error opening file.\n";
        return;
    }
    traverseAndSave(root, outFile);
    outFile.close();

    cout << "Movies saved to file successfully.\n";
}


void loadStoreFromFile(GenreNode*& root, const string& filename, int& animeId, int& kdramaId, int& scienceId) {
    ifstream inFile(filename);
    if (!inFile) {
        cout << "Error opening file for reading.\n";
        return;
    }

    string line;
   // getline(inFile, line); // Skip the header line

    while (getline(inFile, line)) {
        stringstream ss(line);
        string genre, idStr, title;
        if (!getline(ss, genre, ',')) continue;
        if (!getline(ss, idStr, ',')) continue;
        if (!getline(ss, title)) continue;

        int id = stoi(idStr);  // This line is now safe

        GenreNode* genreNode = findGenre(root, genre);
        if (!genreNode) {
            root = insertGenre(root, genre);
            genreNode = findGenre(root, genre);
        }

        genreNode->movieRoot = insertMovie(genreNode->movieRoot, {id, title});

        if (genre == "Anime" && id >= animeId) animeId = id + 1;
        else if (genre == "Kdrama" && id >= kdramaId) kdramaId = id + 1;
        else if (genre == "Science" && id >= scienceId) scienceId = id + 1;
    }

    inFile.close();
    cout << "Movies loaded from " << filename << " successfully.\n";
}


int main() {


    int animeId = 1, kdramaId = 1, scienceId = 1;

    GenreNode *genreRoot = nullptr;
    loadStoreFromFile(genreRoot, "movie.txt", animeId, kdramaId, scienceId);

    genreRoot = insertGenre(genreRoot, "Anime");
    genreRoot = insertGenre(genreRoot, "Kdrama");
    genreRoot = insertGenre(genreRoot, "Science");

    int choice;
    do {
        cout << "\n--- Movie Store ---\n";
        cout << "1. Add Movie\n"
             << "2. Show Movies\n"
             << "3. Update Movie\n"
             << "4. Delete Movie\n"
             << "5. Search By Title\n"
             << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore();
            cout << "Invalid input.\n";
            continue;
        }
        cin.ignore(); // Clear newline from input buffer

        string genre, title, newTitle;
        GenreNode *genreNode;

        switch (choice) {
            case 1:
                addMovie(genreRoot, animeId, kdramaId, scienceId);
                break;
            case 2:
                displayStore(genreRoot);
                break;
            case 3:
                userUpdate(genreRoot);
                break;
            case 4:
                userDelete(genreRoot);
                break;
            case 5:
                userSearch(genreRoot);
                break;
            case 6:
                saveStoreToFile(genreRoot, "movie.txt");
                cout << "Store saved to movie.txt. Exiting...\n";

                break;
            default:
                cout << "Invalid choice.\n";
        }

    }
    while (choice != 6);

    return 0;
}

