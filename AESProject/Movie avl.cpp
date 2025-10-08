#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Movie {
    int id;
    string title;
    int year;
    float rating;
};

struct MovieAVLNode {
    Movie data;
    MovieAVLNode* left;
    MovieAVLNode* right;
    int height;
    MovieAVLNode(const Movie& m) : data(m), left(nullptr), right(nullptr), height(1) {}
};

struct GenreNode {
    string genre;
    GenreNode* left;
    GenreNode* right;
    int height;
    MovieAVLNode* movieRoot;

    GenreNode(const string& g) : genre(g), left(nullptr), right(nullptr), height(1), movieRoot(nullptr) {}
};

int getHeight(MovieAVLNode* node) {
    return node ? node->height : 0;
}

int getHeight(GenreNode* node) {
    return node ? node->height : 0;
}

void updateHeight(MovieAVLNode* node) {
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
}

void updateHeight(GenreNode* node) {
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
}

int getBalance(MovieAVLNode* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

int getBalance(GenreNode* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

MovieAVLNode* rotateLeft(MovieAVLNode* x) {
    MovieAVLNode* y = x->right;
    MovieAVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;


    updateHeight(x);
    updateHeight(y);

    return y;
}

MovieAVLNode* rotateRight(MovieAVLNode* y) {
    MovieAVLNode* x = y->left;
    MovieAVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;


    updateHeight(y);
    updateHeight(x);

    return x;
}

GenreNode* rotateLeft(GenreNode* x) {
    GenreNode* y = x->right;
    GenreNode* T2 = y->left;

    y->left = x;
    x->right = T2;


    updateHeight(x);
    updateHeight(y);

    return y;
}

GenreNode* rotateRight(GenreNode* y) {
    GenreNode* x = y->left;
    GenreNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);

    return x;
}


GenreNode* insertGenre(GenreNode* node, const string& genre) {
    if (!node)
        return new GenreNode(genre);

    if (genre < node->genre)
        node->left = insertGenre(node->left, genre);
    else if (genre > node->genre)
        node->right = insertGenre(node->right, genre);
    else
        return node;

    updateHeight(node);
    int balance = getBalance(node);

    if (balance > 1 && genre < node->left->genre)
        return rotateRight(node); // LL
    if (balance < -1 && genre > node->right->genre)
        return rotateLeft(node); // RR
    if (balance > 1 && genre > node->left->genre) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && genre < node->right->genre) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}


MovieAVLNode* insertMovieAVL(MovieAVLNode* node, const Movie& movie) {
    if (!node) return new MovieAVLNode(movie);

    if (movie.id < node->data.id)
        node->left = insertMovieAVL(node->left, movie);
    else if (movie.id > node->data.id)
        node->right = insertMovieAVL(node->right, movie);
    else
        return node;

    updateHeight(node);
    int balance = getBalance(node);

    if (balance > 1 && movie.id < node->left->data.id)
        return rotateRight(node);
    if (balance < -1 && movie.id > node->right->data.id)
        return rotateLeft(node);
    if (balance > 1 && movie.id > node->left->data.id) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && movie.id < node->right->data.id) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

bool findMovieByID(MovieAVLNode* root, int id, MovieAVLNode*& found) {
    if (!root) return false;
    if (id == root->data.id) {
        found = root;
        return true;
    }
    if (id < root->data.id)
        return findMovieByID(root->left, id, found);
    return findMovieByID(root->right, id, found);
}


MovieAVLNode* searchMovieByID(MovieAVLNode* root, int id) {
    if (!root) return nullptr;
    if (id == root->data.id) return root;
    if (id < root->data.id) return searchMovieByID(root->left, id);
    return searchMovieByID(root->right, id);
}


bool searchMovieByID(GenreNode* root, int id, GenreNode*& genreNode, MovieAVLNode*& movieNode) {
    if (!root) return false;

    movieNode = searchMovieByID(root->movieRoot, id);
    if (movieNode) {
        genreNode = root;
        return true;
    }
    return searchMovieByID(root->left, id, genreNode, movieNode) ||
           searchMovieByID(root->right, id, genreNode, movieNode);
}

void updateMovie(GenreNode* root) {
    int id;
    cout << "Enter movie ID to update: ";
    cin >> id;
    cin.ignore();

    GenreNode* genreNode = nullptr;
    MovieAVLNode* movieNode = nullptr;

    if (!searchMovieByID(root, id, genreNode, movieNode)) {
        cout << "Movie not found.\n";
        return;
    }

    cout << "Enter new title: ";
    getline(cin, movieNode->data.title);
    cout << "Enter new year: ";
    cin >> movieNode->data.year;
    cout << "Enter new rating: ";
    cin >> movieNode->data.rating;
    cin.ignore();

    cout << "Movie updated successfully.\n";
}

GenreNode* findGenre(GenreNode* root, const string& genre) {
    if (!root) return nullptr;
    if (genre == root->genre) return root;
    else if (genre < root->genre) return findGenre(root->left, genre);
    else return findGenre(root->right, genre);
}


MovieAVLNode* deleteMovie(MovieAVLNode* root, int id) {
    if (!root)
        return nullptr;
    if (id < root->data.id) {
        root->left = deleteMovie(root->left, id);
    } else if (id > root->data.id) {
        root->right = deleteMovie(root->right, id);
    } else {

        if (!root->left || !root->right) {
            MovieAVLNode* temp = root->left ? root->left : root->right;
            delete root;
            return temp;
        } else {
            MovieAVLNode* temp = root->right;
            while (temp->left)
                temp = temp->left;
            root->data = temp->data;
            root->right = deleteMovie(root->right, temp->data.id);
        }
    }

    updateHeight(root);

    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0)
        return rotateRight(root);

    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    if (balance < -1 && getBalance(root->right) <= 0)
        return rotateLeft(root);

    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

void deleteMovieFromGenres(GenreNode* root, int id) {
    GenreNode* genreNode = nullptr;
    MovieAVLNode* movieNode = nullptr;

    if (searchMovieByID(root, id, genreNode, movieNode)) {
        genreNode->movieRoot = deleteMovie(genreNode->movieRoot, id);
        cout << " Movie deleted successfully ";
    } else {
        cout << "Movie not found.\n";
    }
}

void addMovieToGenre(GenreNode* root, const string& genre, const Movie& movie) {
    GenreNode* g = findGenre(root, genre);
    if (g)
        g->movieRoot = insertMovieAVL(g->movieRoot, movie);
}

void inorderDisplay(MovieAVLNode* root) {
    if (!root) return;
    inorderDisplay(root->left);
    cout << "  ID: " << root->data.id
         << ", Title: " << root->data.title
         << ", Year: " << root->data.year
         << ", Rating: " << root->data.rating << "\n";
    inorderDisplay(root->right);
}

void displayStore(GenreNode* root) {
    if (!root) return;
    displayStore(root->left);
    cout << "\nGenre: " << root->genre << "\n";
    if (!root->movieRoot) {
        cout << "  No movies.\n";
    } else {
        inorderDisplay(root->movieRoot);
    }
    displayStore(root->right);
}

void saveMovies(MovieAVLNode* root, const string& genre, ofstream& out) {
    if (!root) return;
    saveMovies(root->left, genre, out);
    out << genre << "," << root->data.id << "," << root->data.title << ","
        << root->data.year << "," << root->data.rating << "\n";
    saveMovies(root->right, genre, out);
}

void saveGenreToFile(GenreNode* node, ofstream& out) {
    if (!node) return;
    saveGenreToFile(node->left, out);
    saveMovies(node->movieRoot, node->genre, out);
    saveGenreToFile(node->right, out);
}

void saveToFile(GenreNode* root, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "Failed to open file for saving.\n";
        return;
    }
    saveGenreToFile(root, out);
    out.close();
    cout << "Movies saved to file.\n";
}
GenreNode* loadFromFile(const string& filename) {
    GenreNode* root = nullptr;
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "File not found. Starting with empty store.\n";
        return nullptr;
    }

    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        string genre, idStr, title, yearStr, ratingStr;

        getline(ss, genre, ',');
        getline(ss, idStr, ',');
        getline(ss, title, ',');
        getline(ss, yearStr, ',');
        getline(ss, ratingStr);

        Movie movie{stoi(idStr), title, stoi(yearStr), stof(ratingStr)};
        root = insertGenre(root, genre);
        addMovieToGenre(root, genre, movie);
    }

    in.close();
    cout << "Data loaded successfully.\n";
    return root;
}
void collectGenres(GenreNode* node, vector<GenreNode*>& list) {
    if (!node) return;
    collectGenres(node->left, list);
    list.push_back(node);
    collectGenres(node->right, list);
}

int main() {
    GenreNode* root = loadFromFile("m.txt");

    while (true) {
        cout << "\n===== Movie Store Menu =====\n"
             << "1. Add Genre\n"
             << "2. Add Movie\n"
             << "3. Display Store\n"
             << "4. Update Movie\n"
             << "5. Delete Movie\n"
             << "6. Save and Exit\n"
             << "Choose an option: ";

        int choice;
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string genre;
            cout << "Enter genre name: ";
            getline(cin, genre);
            root = insertGenre(root, genre);
        } else if (choice == 2) {
            vector<GenreNode*> genres;
            collectGenres(root, genres);
            if (genres.empty()) {
                cout << "No genres available. Add a genre first.\n";
                continue;
            }

            cout << "Available genres:\n";
            int number = 1;
            for (int i = 0; i < genres.size(); i++) {
                GenreNode* genre = genres[i];
                cout << number << ". " << genre->genre << "\n";
                number++;
            }


            int index;
            cout << "Select genre number: ";
            cin >> index;
            cin.ignore();

            if (index < 1 || index > genres.size()) {
                cout << "Invalid genre selection.\n";
                continue;
            }

            Movie movie;
            cout << "Enter movie ID: ";
            cin >> movie.id;
            cin.ignore();

            GenreNode* gNode = nullptr;
            MovieAVLNode* mNode = nullptr;
            if (searchMovieByID(root, movie.id, gNode, mNode)) {
                cout << "Movie ID already exists in genre '" << gNode->genre << "'.\n";
                continue;
            }

            cout << "Enter title: ";
            getline(cin, movie.title);
            cout << "Enter year: ";
            cin >> movie.year;
            cout << "Enter rating: ";
            cin >> movie.rating;
            cin.ignore();
            GenreNode* selectedGenre = genres[index - 1];
            string genreName = selectedGenre->genre;
            addMovieToGenre(root, genreName, movie);


        } else if (choice == 3) {
            displayStore(root);
        } else if (choice == 4) {
            updateMovie(root);
        } else if (choice == 5) {
        int id;
        cout << "Enter movie ID to delete: ";
        cin >> id;
        deleteMovieFromGenres(root, id);
        } else if (choice == 6) {
            saveToFile(root, "m.txt");
            break;
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
