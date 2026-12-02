#include "app.hpp"
#include <iostream>
#include <sstream>

// =========================================================
// COMMAND
// =========================================================

Command::Command(const std::string& name,
                 const std::string* aliasList,
                 std::size_t nbAlias,
                 std::size_t nbArgs,
                 const std::string& description,
                 bool required,
                 bool immediate,
                 void (*fargs)(const std::string*, std::size_t),
                 void (*fdevUser)())
    : name(name),
      alias(nullptr),
      nbAlias(nbAlias),
      nbArgs(nbArgs),
      description(description),
      required(required),
      immediate(immediate),
      fargs(fargs),
      fdevUser(fdevUser) {
    if (nbAlias > 0 && aliasList != nullptr) {
        alias = new std::string[nbAlias];
        for (std::size_t i = 0; i < nbAlias; ++i) {
            alias[i] = aliasList[i];
        }
    }
}

Command::~Command() {
    delete[] alias;
}

Command::Command(const Command& rhs)
    : name(rhs.name),
      alias(nullptr),
      nbAlias(rhs.nbAlias),
      nbArgs(rhs.nbArgs),
      description(rhs.description),
      required(rhs.required),
      immediate(rhs.immediate),
      fargs(rhs.fargs),
      fdevUser(rhs.fdevUser) {
    if (nbAlias > 0 && rhs.alias != nullptr) {
        alias = new std::string[nbAlias];
        for (std::size_t i = 0; i < nbAlias; ++i) {
            alias[i] = rhs.alias[i];
        }
    }
}

Command& Command::operator=(const Command& rhs) {
    if (this != &rhs) {
        delete[] alias;
        alias = nullptr;
        name = rhs.name;
        nbAlias = rhs.nbAlias;
        nbArgs = rhs.nbArgs;
        description = rhs.description;
        required = rhs.required;
        immediate = rhs.immediate;
        fargs = rhs.fargs;
        fdevUser = rhs.fdevUser;

        if (nbAlias > 0 && rhs.alias != nullptr) {
            alias = new std::string[nbAlias];
            for (std::size_t i = 0; i < nbAlias; ++i) {
                alias[i] = rhs.alias[i];
            }
        }
    }
    return *this;
}

const std::string& Command::getName() const { return name; }
const std::string* Command::getAlias() const { return alias; }
std::size_t Command::getNbAlias() const { return nbAlias; }
std::size_t Command::getNbArgs() const { return nbArgs; }
const std::string& Command::getDescription() const { return description; }
bool Command::isRequired() const { return required; }
bool Command::isImmediate() const { return immediate; }

bool Command::matches(const std::string& token) const {
    if (name == token) return true;
    for (std::size_t i = 0; i < nbAlias; ++i) {
        if (alias[i] == token) return true;
    }
    return false;
}

void Command::appliquerArgs(const std::string* args, std::size_t count) {
    if (fargs != nullptr) {
        fargs(args, count);
    }
}

void Command::appliquerTraitement() {
    if (fdevUser != nullptr) {
        fdevUser();
    }
}

void Command::afficherAide() const {
    std::cout << "  " << name;
    for (std::size_t i = 0; i < nbAlias; ++i) {
        std::cout << ", " << alias[i];
    }
    if (nbArgs > 0) {
        std::cout << " <" << nbArgs << " arg(s)>";
    }
    std::cout << " : " << description;
    if (required) std::cout << " [obligatoire]";
    std::cout << "\n";
}

Command* Command::clone() const {
    return new Command(*this);
}

// =========================================================
// TARGETS (Zéro réallocation grâce à la liste chaînée)
// =========================================================

Targets::Targets(const std::string& description, bool estVide)
    : description(description),
      estVide(estVide),
      head(nullptr),
      tail(nullptr),
      count(0) {}

Targets::~Targets() {
    clear();
}

Targets::Targets(const Targets& rhs)
    : description(rhs.description),
      estVide(rhs.estVide),
      head(nullptr),
      tail(nullptr),
      count(0) {
    TargetNode* curr = rhs.head;
    while (curr != nullptr) {
        addTarget(curr->value);
        curr = curr->next;
    }
}

Targets& Targets::operator=(const Targets& rhs) {
    if (this != &rhs) {
        clear();
        description = rhs.description;
        estVide = rhs.estVide;
        TargetNode* curr = rhs.head;
        while (curr != nullptr) {
            addTarget(curr->value);
            curr = curr->next;
        }
    }
    return *this;
}

const std::string& Targets::getDescription() const { return description; }
bool Targets::isEmpty() const { return count == 0; }
bool Targets::isCanBeEmpty() const { return estVide; }
const TargetNode* Targets::getHead() const { return head; }
std::size_t Targets::size() const { return count; }

void Targets::addTarget(const std::string& target) {
    TargetNode* node = new TargetNode{target, nullptr};
    if (tail == nullptr) {
        head = node;
        tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    ++count;
}

void Targets::clear() {
    TargetNode* curr = head;
    while (curr != nullptr) {
        TargetNode* toDelete = curr;
        curr = curr->next;
        delete toDelete;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

// =========================================================
// PARSING (Liste chaînée polymorphe)
// =========================================================

Parsing::Parsing(const Targets& targets)
    : head(nullptr),
      tail(nullptr),
      nbCommands(0),
      targets(targets) {}

Parsing::~Parsing() {
    CommandNode* curr = head;
    while (curr != nullptr) {
        CommandNode* toDelete = curr;
        curr = curr->next;
        delete toDelete->cmd; // Détruit l'objet Command ou Help
        delete toDelete;      // Détruit le maillon
    }
}

Parsing::Parsing(const Parsing& rhs)
    : head(nullptr),
      tail(nullptr),
      nbCommands(0),
      targets(rhs.targets) {
    CommandNode* curr = rhs.head;
    while (curr != nullptr) {
        addCommand(curr->cmd->clone());
        curr = curr->next;
    }
}

Parsing& Parsing::operator=(const Parsing& rhs) {
    if (this != &rhs) {
        // Libérer l'existant
        CommandNode* curr = head;
        while (curr != nullptr) {
            CommandNode* toDelete = curr;
            curr = curr->next;
            delete toDelete->cmd;
            delete toDelete;
        }
        head = tail = nullptr;
        nbCommands = 0;

        targets = rhs.targets;
        CommandNode* src = rhs.head;
        while (src != nullptr) {
            addCommand(src->cmd->clone());
            src = src->next;
        }
    }
    return *this;
}

void Parsing::addCommand(Command* newCmd) {
    CommandNode* node = new CommandNode{newCmd, nullptr};
    if (tail == nullptr) {
        head = node;
        tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    ++nbCommands;
}

void Parsing::addCommand(const std::string& name,
                         const std::string* aliasList,
                         std::size_t nbAlias,
                         std::size_t nbArgs,
                         const std::string& description,
                         bool required,
                         bool immediate,
                         void (*fargs)(const std::string*, std::size_t),
                         void (*fdevUser)()) {
    addCommand(new Command(name, aliasList, nbAlias, nbArgs, description,
                           required, immediate, fargs, fdevUser));
}

void Parsing::addHelpCommand() {
    addCommand(new Help(this));
}

Command* Parsing::findCommand(const std::string& token) const {
    CommandNode* curr = head;
    while (curr != nullptr) {
        if (curr->cmd->matches(token)) {
            return curr->cmd;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool Parsing::isPresent(const std::string& nameOrAlias) const {
    return findCommand(nameOrAlias) != nullptr;
}

const Targets& Parsing::getTargets() const { return targets; }
const CommandNode* Parsing::getCommandsHead() const { return head; }

bool Parsing::parser(const std::string& line) {
    targets.clear();

    // 1. Découpage simple des mots de la ligne de commande
    std::istringstream iss(line);
    std::string word;
    std::size_t nbTokens = 0;
    while (iss >> word) ++nbTokens;

    if (nbTokens == 0) {
        return targets.isCanBeEmpty();
    }

    std::string* tokens = new std::string[nbTokens];
    iss.clear();
    iss.seekg(0);
    for (std::size_t i = 0; i < nbTokens; ++i) {
        iss >> tokens[i];
    }

    // Garder trace des commandes vues pour vérifier les "required"
    bool* seen = new bool[nbCommands];
    for (std::size_t i = 0; i < nbCommands; ++i) seen[i] = false;

    // 2. Analyse des tokens
    for (std::size_t i = 0; i < nbTokens; ++i) {
        Command* cmd = findCommand(tokens[i]);

        if (cmd != nullptr) {
            // Vérifier qu'il reste assez d'arguments sur la ligne
            if (i + cmd->getNbArgs() >= nbTokens) {
                std::cerr << "Erreur : arguments manquants pour " << tokens[i] << "\n";
                delete[] tokens;
                delete[] seen;
                return false;
            }

            // Marquer comme vue
            std::size_t idx = 0;
            for (CommandNode* c = head; c != nullptr; c = c->next, ++idx) {
                if (c->cmd == cmd) seen[idx] = true;
            }

            // Récupérer les arguments de la commande
            std::size_t n = cmd->getNbArgs();
            std::string* cmdArgs = (n > 0) ? new std::string[n] : nullptr;
            for (std::size_t k = 0; k < n; ++k) {
                cmdArgs[k] = tokens[i + 1 + k];
            }

            cmd->appliquerArgs(cmdArgs, n);
            cmd->appliquerTraitement();
            delete[] cmdArgs;

            // Si commande immédiate (ex: --help), on s'arrête tout de suite
            if (cmd->isImmediate()) {
                cmd->afficherAide();
                delete[] tokens;
                delete[] seen;
                return true;
            }

            i += n; // Avancer après les arguments consommés
        } else {
            // Si ce n'est pas une commande connue, c'est une cible (target)
            if (!tokens[i].empty() && tokens[i][0] == '-') {
                std::cerr << "Erreur : option inconnue " << tokens[i] << "\n";
                delete[] tokens;
                delete[] seen;
                return false;
            }
            targets.addTarget(tokens[i]);
        }
    }

    // 3. Vérification des commandes obligatoires (required)
    std::size_t idx = 0;
    for (CommandNode* c = head; c != nullptr; c = c->next, ++idx) {
        if (c->cmd->isRequired() && !seen[idx]) {
            std::cerr << "Erreur : option obligatoire manquante : " << c->cmd->getName() << "\n";
            delete[] tokens;
            delete[] seen;
            return false;
        }
    }

    delete[] tokens;
    delete[] seen;

    // 4. Vérification des cibles (targets)
    if (targets.isEmpty() && !targets.isCanBeEmpty()) {
        std::cerr << "Erreur : au moins une cible est requise (" << targets.getDescription() << ")\n";
        return false;
    }

    return true;
}

// =========================================================
// HELP (Classe fille polymorphe)
// =========================================================

Help::Help(const Parsing* parser)
    : Command("--help", new std::string[1]{"-h"}, 1, 0,
              "Affiche l'aide du programme", false, true, nullptr, nullptr),
      parserRef(parser) {}

void Help::afficherAide() const {
    std::cout << "Usage : programme [OPTIONS] "
              << parserRef->getTargets().getDescription()
              << (parserRef->getTargets().isCanBeEmpty() ? "*" : "+") << "\n\nOptions :\n";

    const CommandNode* curr = parserRef->getCommandsHead();
    while (curr != nullptr) {
        curr->cmd->afficherAide(); // Appel polymorphique
        curr = curr->next;
    }
}

Command* Help::clone() const {
    return new Help(*this);
}