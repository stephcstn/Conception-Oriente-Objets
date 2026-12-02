#pragma once
#include <string>
#include <cstddef>

// ================= COMMAND =================
class Command {
private:
    std::string name;
    std::string* alias;
    std::size_t nbAlias;
    std::size_t nbArgs;
    std::string description;
    bool required;
    bool immediate;
    void (*fargs)(const std::string*, std::size_t);
    void (*fdevUser)();

public:
    Command(const std::string& name,
            const std::string* aliasList,
            std::size_t nbAlias,
            std::size_t nbArgs,
            const std::string& description,
            bool required,
            bool immediate,
            void (*fargs)(const std::string*, std::size_t),
            void (*fdevUser)() = nullptr);

    virtual ~Command();
    Command(const Command& rhs);
    Command& operator=(const Command& rhs);

    const std::string& getName() const;
    const std::string* getAlias() const;
    std::size_t getNbAlias() const;
    std::size_t getNbArgs() const;
    const std::string& getDescription() const;
    bool isRequired() const;
    bool isImmediate() const;
    
    bool matches(const std::string& token) const;
    void appliquerArgs(const std::string* args, std::size_t count);
    void appliquerTraitement();
    virtual void afficherAide() const;
    virtual Command* clone() const;
};

// ================= TARGETS (Liste chaînée) =================
struct TargetNode {
    std::string value;
    TargetNode* next;
};

class Targets {
private:
    std::string description;
    bool estVide;
    TargetNode* head;
    TargetNode* tail;
    std::size_t count;

public:
    Targets(const std::string& description, bool estVide = false);
    ~Targets();
    Targets(const Targets& rhs);
    Targets& operator=(const Targets& rhs);

    const std::string& getDescription() const;
    bool isEmpty() const;
    bool isCanBeEmpty() const;

    void addTarget(const std::string& target);
    const TargetNode* getHead() const;
    std::size_t size() const;
    void clear();
};

// ================= PARSING (Liste chaînée polymorphe) =================
struct CommandNode {
    Command* cmd; // Pointeur polymorphe (Command* ou Help*)
    CommandNode* next;
};

class Parsing {
private:
    CommandNode* head;
    CommandNode* tail;
    std::size_t nbCommands;
    Targets targets;

    void addCommand(Command* newCmd);
    Command* findCommand(const std::string& token) const;

public:
    explicit Parsing(const Targets& targets);
    ~Parsing();
    Parsing(const Parsing& rhs);
    Parsing& operator=(const Parsing& rhs);

    void addCommand(const std::string& name,
                    const std::string* aliasList,
                    std::size_t nbAlias,
                    std::size_t nbArgs,
                    const std::string& description,
                    bool required,
                    bool immediate,
                    void (*fargs)(const std::string*, std::size_t),
                    void (*fdevUser)() = nullptr);

    void addHelpCommand(); // Ajoute automatiquement l'objet polymorphe Help

    bool isPresent(const std::string& nameOrAlias) const;
    const Targets& getTargets() const;
    const CommandNode* getCommandsHead() const;
    bool parser(const std::string& line);
};

// ================= HELP =================
class Help : public Command {
private:
    const Parsing* parserRef; // Référence vers le parseur pour lire commandes et cibles

public:
    explicit Help(const Parsing* parser);

    void afficherAide() const override;
    Command* clone() const override;
};