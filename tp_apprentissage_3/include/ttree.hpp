template <typename T>

class ttree {
    private:
        struct node {
            T valeur;
            node* gauche;
            node* droit;
            node(const T& v) : valeur(v) , gauche(nullptr) , droit(nullptr) {};
        };

        node* racine;
        std::size_t taille;

    public:
        ttree() : racine(nullptr) , taille(0){}
        ~ttree() {
            detruireArbre();
            racine = nullptr;
            taille = 0;
        }

        ttree(const ttree& rhs) : racine(nullptr) , taille(0){
            racine = copy(rhs);
            taille = rhs.taille;
        }

        ttree& operator=(const ttree& rhs){
            if (this == &rhs){
                return *this;
            }

            node* racine_tmp = copy(rhs);

            detruireArbre();
            racine = nullptr;

            racine = racine_tmp;
            taille = rhs.taille;

            return *this;
        }

        void detruireArbre_aux(node* n){
            if (n == nullptr){
                return;
            }
            detruireArbre_aux(n->gauche);
            detruireArbre_aux(n->droit);
            delete n;
        }

        void detruireArbre(){
            detruireArbre_aux(racine);
        }

        node* copy_aux(node* n){
            if (n == nullptr){
                return nullptr;
            }

            node* newNode = new node(n->valeur);
            newNode->gauche = copy_aux(n->gauche);
            newNode->droit = copy_aux(n->droit);

            return newNode;
        }

        node* copy(const ttree& rhs){
            return copy_aux(rhs.racine);
        }

        void add_aux(node*& n, const T& v) {
            if (n == nullptr) {
                n = new node(v); // Accroche le nouveau noeud au bon endroit !
                taille++;
                return;
            }
            if (v < n->valeur) {
                add_aux(n->gauche, v);
            } else {
                add_aux(n->droit, v);
            }
        }

        ttree& add(const T& v) {
            add_aux(racine, v);
            return *this;
        }

        bool search_aux(const node* n, const T& v) const{
            if (n == nullptr){ 
                return false;
            }

            if (n->valeur == v){
                return true;
            }

            return search_aux(n->gauche,v) || search_aux(n->droit,v);
        }

        bool search(const T& v) const{
            return search_aux(racine,v);
        }

        class ttree_it {
        private:
            struct stackNode{
                T valeur;
                stackNode* next;
                stackNode(const T& v, stackNode* n = nullptr) : valeur(v) , next(n) {}
            };

            stackNode* head;
        public:
            ttree_it() : head(nullptr) {}

            ttree_it(const node* n) : head(nullptr){
                treeToStack(n);
            }

            ~ttree_it(){
                clear();
            }

            ttree_it(const ttree_it& rhs) {
                if (rhs.head == nullptr){
                    head = nullptr;
                    return;
                }

                head = new stackNode(rhs.head->valeur);
                stackNode* current_rhs = rhs.head->next;

                while(current_rhs != nullptr){
                    add(current_rhs->valeur);
                }
            }

            ttree_it& operator=(const ttree_it& rhs){
                if (this == &rhs){
                    return *this;
                }

                if (rhs.head == nullptr){
                    head = nullptr;
                    return *this;
                }

                stackNode* head_tmp = new stackNode(rhs.head->valeur);

                stackNode* current_rhs = rhs.head->next;

                while(current_rhs != nullptr){
                    stackNode* newNode = new stackNode(rhs.head->valeur,head_tmp);
                    head_tmp = newNode;
                    current_rhs = current_rhs->next;
                }

                clear();
                head = head_tmp;

                return *this
            }

            void treeToStack(const node* n){
                if (n == nullptr){
                    return;
                }

                treeToStack(n->droit);
                add(n->valeur);
                treeToStack(n->gauche);
            }

            ttree_it& add(const T& v){
                stackNode* newNode = new stackNode(v,head);
                head = newNode;
                return *this;
            }

            ttree_it& clear() {
                if (head == nullptr){
                    return *this;
                }

                stackNode* current = head;

                while(current != nullptr){
                    stackNode* toDelete = current;
                    head = current->next;
                    current = current->next;
                    delete toDelete;
                }

                head = nullptr;

                return *this;
            }

            T& operator*() const{
                return head->valeur;
            }
            ttree_it& operator++(){
                stackNode* toDelete = head;
                head = head->next;
                delete toDelete;
                return *this;
            }
            bool operator==(const ttree_it& rhs) const{
                return head == rhs.head; 
            }
            bool operator!=(const ttree_it& rhs) const{
                return head != rhs.head;
            }
        
        };

        ttree_it begin(){
            return ttree_it(racine);
        }
        ttree_it end(){
            return ttree_it(nullptr);
        }

};

