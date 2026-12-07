template <typename T>

struct node {
    T val;
    node* next;
    node(const T& v, node* n = nullptr) : val(v), next(n) {}
};

template <typename T>

class list {
private:
    node<T>* head;
    std::size_t length;

public:
    list() : head(nullptr) , length (0) {}
    ~list() {
        clear();
    }

    list(const list& rhs) : head(nullptr) , length(rhs.length) {
        if (rhs.head == nullptr) {
            return;
        }

        head = new node<T>(rhs.head->val);

        node* current = head;
        node* current_rhs = rhs.head->next;

        while (current_rhs != nullptr) {
            node* newNode = new node<T>(current_rhs->val);
            current->next = newNode;
            current = current->next;
            current_rhs = current_rhs->next;
        }
    }

    list& operator=(const list& rhs){
        if (this == &rhs){
            return *this;
        }

        clear();

        if (rhs.head == nullptr) {
            return *this;
        }

        head = new node<T>(rhs.head->val);

        node* current = head;
        node* current_rhs = rhs.head->next;

        while (current_rhs != nullptr) {
            node* newNode = new node<T>(current_rhs->val);
            current->next = newNode;
            current = current->next;
            current_rhs = current_rhs->next;
        }

        length = rhs.length;

        return *this;
    }

    list& operator+=(connt T& val){
        return addEnd(val);
    }

    bool operator==(const list& rhs) const{
        if (this == &rhs){
            return true;
        }

        if (length != rhs.length){
            return false;
        }

        node* current = head;
        node* current_rhs = rhs.head;

        while(current != nullptr) {
            if (current->val != current_rhs->val){
                return false;
            }
            current = current->next;
            current_rhs = current_rhs->next;
        }

        return true;
    }

    list& addBegin(const T& val){
        node* newNode = new node<T>(val,head);
        head = newNode;
        length++;
        return *this;
    }

    list& addEnd(const T& val){
        node* newNode = new node<T>(val);

        if (head != nullptr){
            node* current = head;
            while(current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        } else {
            head = newNode;
        }

        length++;

        return *this;
    }

    void clear() {
        node* current = head;
        while (current != nullptr){
            node* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
        length = 0;
    }

    class list_it{
        private:
        node<T>* current;
        public:
        list_it(const node<T>* curr) : current(curr) {}
        T& operator*(){
            return current->val;
        }
        list_it& operator++(){
            current = current->next;
            return *this;
        }
        bool operator!=(const list_it& rhs) const{
            return current != rhs.current;
        }
        bool operator==(const list_it& rhs) const{
            return current == rhs.current;
        }
    }

    list_it begin(){
        return list_it(head);
    }
    list_it end(){
        return list_it(nullptr);
    }

};