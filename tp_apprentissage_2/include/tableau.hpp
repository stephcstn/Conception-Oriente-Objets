template <typename T>

class Vecteur {
private:
    T* donnees;         
    std::size_t taille;  
    std::size_t capacite;

public:
    Vecteur() : donnees(new T[2]) , taille(0) , capacite(2) {
    }
    Vecteur(const std::size_t c) : donnees(new T[c]) , taille(0) , capacite(c) {

    }

    ~Vecteur(){
        delete[] donnees;
    }

    Vecteur(const Vecteur& rhs) : donnees(new T[rhs.capacite]) , taille(rhs.taille) , capacite(rhs.capacite) {
        for (std::size_t i = 0; i < taille; ++i) {
            donnees[i] = rhs.donnees[i];
        }
    }

    Vecteur& operator=(const Vecteur& rhs) {
        if (this == &rhs){
            return *this;
        }

        T* donnees_tmp = new T[rhs.capacite];

        for (size_t i = 0; i < rhs.taille ; i++) {
            donnees_tmp[i] = rhs.donnees[i];
        }

        delete[] donnees;
        donnees = nullptr;

        donnees = donnees_tmp;
        taille = rhs.taille;
        capacite = rhs.capacite;

        return *this;
    }

    Vecteur& redimensionner(std::size_t nouvelleCapacite) {
        if (nouvelleCapacite == 0 || nouvelleCapacite < taille) {
            throw std::invalid_argument("redimensionner erreur : dimensions incompatibles.");
        }

        T* donnees_tmp = new T[nouvelleCapacite];
        for (std::size_t i = 0; i < taille; ++i) {
            donnees_tmp[i] = donnees[i];
        }

        delete[] donnees;
        donnees = donnees_tmp;
        capacite = nouvelleCapacite;

        return *this;
    }

    Vecteur& ajouterFin(const T& val) {
        if (capacite == taille){
            redimensionner(capacite*2);
        }

        donnees[taille] = val;
        taille++;

        return *this;
    }

    T& operator[](std::size_t index){
        if (index < 0 || index > taille-1) {
            throw std::out_of_range("index hors limites");
        }
        return donnees[index];
    }
    
    const T& operator[](std::size_t index) const{
        if (index < 0 || index > taille-1) {
            throw std::out_of_range("index hors limites");
        }
        return donnees[index];
    }

    Vecteur& operator+=(const T& val) {
        return ajouterFin(val);
    }

    class tableau_it {
        private:
        T* donnees;
        std::size_t pos;

        public:
        tableau_it(const T* d, const std::size_t p) : current(d), pos(p){}
        T& operator*(){
            return donnees[pos];
        }

        tableau_it& operator++(){
            pos++;
            return *this;
        }
        bool operator!=(const tableau_it& rhs){
            return donnees != rhs.donnees || pos != rhs.pos;
        }

        bool operator==(const tableau_it& rhs){
            return donnees == rhs.donnees || pos == rhs.pos;
        }
    };

    tableau_it begin() const{
        return tableau_it(donnees,0);
    }
    tableau_it end() const {
        return tableau_it(donnees,taille);
    }

};