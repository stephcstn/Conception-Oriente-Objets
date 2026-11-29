#include <fstream>
#include <chrono>
#include <iostream>
#include <fstream>
#include <array>
#include <string>
#include <set>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <type_traits>

template <typename T>

class Grid{
    private:
    T **grid;
    size_t width;
    size_t height;

    public:
    Grid() : width(4) , height(4) {
        const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        char c;
        size_t indice;
        srand(time(NULL));

        grid = new T *[width];

        for (size_t i = 0; i < width ; i++){
            grid[i] = new T[height];
            for (size_t j = 0; j < height ; j++){
                if constexpr (std::is_same_v<T, char>) {
                    // Comportement Boggle : lettre aléatoire 'A'..'Z'
                    (*this)(i, j) = 'A' + std::rand() % 26;
                } else {
                    // Pour bool -> false, pour int -> 0, etc.
                    (*this)(i, j) = T();
                }
            }
        }
    }

    Grid(const size_t p_width, const size_t p_height) : width(p_width) , height(p_height) {
        const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        char c;
        size_t indice;
        srand(time(NULL));

        grid = new T *[width];

        for (size_t i = 0; i < width ; i++){
            grid[i] = new T[height];
            for (size_t j = 0; j < height ; j++){
                if constexpr (std::is_same_v<T, char>) {
                    // Comportement Boggle : lettre aléatoire 'A'..'Z'
                    (*this)(i, j) = 'A' + std::rand() % 26;
                } else {
                    // Pour bool -> false, pour int -> 0, etc.
                    (*this)(i, j) = T();
                }
            }
        }
    }


    Grid(const Grid<T> &rhs) : width(rhs.width) , height(rhs.height){
        grid = new T*[rhs.width];
        for (size_t i = 0; i < width ; i++){
            grid[i] = new T[height];
            for (size_t j = 0; j < height ; j++){
                grid[i][j] = rhs.grid[i][j];
            }
        }
    }

    ~Grid(){
        for (size_t i = 0 ; i < width ; i++){
            delete[] grid[i];
        }
        delete[] grid;
        grid = nullptr;
        width = 0;
        height = 0;
    }

    bool operator==(const Grid<T> &rhs) const{
        if (this == &rhs) {
            return true;
        }

        if (width != rhs.width || height != rhs.height){
            return false;
        }

        for (size_t i = 0 ; i < width ; i++){
            for (size_t j = 0 ; j < height ; j++){
                if (grid[i][j] != rhs.grid[i][j]){
                    return false;
                }
            }
        }

        return true;
    }

    Grid<T> &operator=(const Grid<T> &rhs){
        if (this == &rhs) {
            return *this;
        }

        T **grid_tmp = new T*[rhs.width];

        for (size_t i = 0; i < rhs.width; i++)
        {
            grid_tmp[i] = new T[rhs.height];
            for (size_t j = 0 ; j < rhs.height ; j++){
                grid_tmp[i][j] = rhs.grid[i][j];
            }
        }

        for (size_t i = 0 ; i < width ; i++){
            delete[] grid[i];
        }

        delete[] grid;
        grid = grid_tmp;
        width = rhs.width;
        height = rhs.height;

        return *this;
    }

    T& operator()(const int i, const int j){
        return grid[i][j];
    }

    const T& operator()(const int i, const int j) const{
        return grid[i][j];
    }

    const size_t nb_width() const{
        return width;
    }

    const size_t nb_height() const{
        return height;
    }


};

template <typename T, size_t N = 26>

class ltree{
    private:
    std::array<ltree<T, N>*,N> dico;
    bool end;
    public:
    ltree() : dico({}), end(false){
    }

    ltree(const ltree<T,N> &rhs) :  dico({}), end(rhs.end){
        for (size_t i = 0 ; i < rhs.dico.size() ; i++){
            if (rhs.dico[i] != nullptr){
                dico[i] = new ltree<T, N>(*rhs.dico[i]); // Appelle récursivement le constructeur de copie !
            }
        }
    }

    ~ltree(){
        for (size_t i = 0 ; i < dico.size() ; i++){
            delete dico[i];
        }
    }

    ltree<T,N> &operator=(const ltree<T,N> &rhs){
        if (this == &rhs) {
            return *this;
        }

        std::array<ltree<T, N>*,N> dico_tmp{};

        for (size_t i = 0; i < rhs.dico.size(); i++)
        {
            if (rhs.dico[i] != nullptr){
                dico_tmp[i] = new ltree<T, N>(*rhs.dico[i]);
            }
        }

        for (size_t i = 0 ; i < dico.size() ; i++){
            delete dico[i];
        }

        dico = dico_tmp;
        end = rhs.end;

        return *this;
    }

    bool add(const std::string& word) {
    ltree<T, N>* current = this;
    for (char c : word) {
        int index = c - 'a';

        if (index < 0 || index > 25) {
            continue;
        }

        if (current->dico[index] == nullptr) {
            current->dico[index] = new ltree<T, N>();
        }
        current = current->dico[index];
    }
    current->end = true;
    return true;
}

    bool contains(const std::string& word) const{
        const ltree<T, N>* current = this;
        for (char c : word){
            int index = c - 'a';

            if (index < 0 || index > 25) {
                continue;
            }

            if (current->dico[index] == nullptr){
                return false;
            }
            current = current->dico[index];
        }
        return current->end;
    }

    bool startsWith(const std::string& prefix) const {
        const ltree<T, N>* current = this;
        for (char c : prefix){
            int index = c - 'a';

            if (index < 0 || index > 25) {
                continue;
            }

            if (current->dico[index] == nullptr){
                return false;
            }
            current = current->dico[index];
        }
        return true;
    }

    void loadFile(const std::string &FilePath) {
        auto debut = std::chrono::high_resolution_clock::now();

        std::ifstream dicoFile(FilePath);

        if (!dicoFile.is_open()) {
            throw std::runtime_error("Fichier introuvable : " + FilePath);
        }

        std::string line;

        while (std::getline(dicoFile, line)) {
            // Ignore les lignes vides (notamment à la fin du fichier)
            if (!line.empty()) {
                this->add(line);
            }
        }

        auto fin = std::chrono::high_resolution_clock::now();
        auto temps = std::chrono::duration_cast<std::chrono::milliseconds>(fin - debut).count();
        std::cerr << "Temps chargement dico : " << temps << " ms" << std::endl;
    }
};

template <typename T, size_t N = 26>

class Boggle{
    private:
    Grid<T> grid;
    ltree<char,N> dico;

    public:
    Boggle(const std::string &FilePath) : grid() , dico() {
        dico.loadFile(FilePath);
    }

    Boggle(const Grid<T> &g, const std::string &FilePath) : grid(g) , dico() {
        dico.loadFile(FilePath);
    }

    void findWords_aux(int i, int j, Grid<bool>& visite, std::string mot, std::set<std::string>& resultats) const
    {
        if (i < 0 || i >= grid.nb_width() || j < 0 || j >= grid.nb_height() || visite(i, j)) {
            return;
        }

        // Convertir en minuscule pour correspondre à ltree ('a'..'z')
        mot += static_cast<char>(std::tolower(grid(i, j)));

        if (!dico.startsWith(mot)) {
            return;
        }

        if (mot.size() >= 3 && dico.contains(mot)) {
            resultats.insert(mot);
        }

        visite(i, j) = true;
        for (int di = -1; di <= 1; ++di) {
            for (int dj = -1; dj <= 1; ++dj) {
                findWords_aux(i + di, j + dj, visite, mot, resultats);
            }
        }
        visite(i, j) = false;
    }

    void findWords(int i, int j, std::set<std::string>& resultats) const
    {
        Grid<bool> visite(grid.nb_width(), grid.nb_height());
        std::string mot = "";
        findWords_aux(i, j, visite, mot, resultats);
    }

    std::set<std::string> findWords() const {
        auto debut = std::chrono::high_resolution_clock::now();

        std::set<std::string> resultats;
        for (size_t i = 0; i < grid.nb_width(); ++i) {
            for (size_t j = 0; j < grid.nb_height(); ++j) {
                findWords(i,j, resultats);
            }
        }

        auto fin = std::chrono::high_resolution_clock::now();
        auto temps = std::chrono::duration_cast<std::chrono::milliseconds>(fin - debut).count();
        std::cerr << "Temps chargement Trouver Mots : " << temps << " ms" << std::endl;

        return resultats;
    }
};