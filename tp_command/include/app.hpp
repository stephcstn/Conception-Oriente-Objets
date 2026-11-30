#pragma once
#include <string>
#include <vector>
#include <functional>

class Command {
private:
    std::string name;
    std::vector<std::string> Alias;
    std::size_t nbArgs;
    std::string description;
    bool required;
    bool immediate;
    std::function<void(const std::vector<std::string>&)> fargs;
    std::function<void()> fdevUser;

public:
    Command(const std::string& name,
            const std::vector<std::string>& Alias,
            std::size_t nbArgs,
            const std::string& description,
            bool required,
            bool immediate,
            std::function<void(const std::vector<std::string>&)> fargs,
            std::function<void()> fdevUser = nullptr);

    virtual ~Command() = default;

    const std::string& getName() const;
    const std::vector<std::string>& getAlias() const;
    std::size_t getNbArgs() const;
    const std::string& getDescription() const;
    bool isRequired() const;
    bool isImmediate() const;

    void appliquerArgs(const std::vector<std::string>& args);
    void appliquerTraitement();
    virtual void afficherAide() const;
};

class Targets {
private:
    std::string name;
    std::string description;
    bool isEmpty;
    std::vector<std::string> values;

public:
    Targets(const std::string& name,
            const std::string& description,
            bool isEmpty = false);

    const std::string& getName() const;
    const std::string& getDescription() const;
    bool isEmpty() const;

    void addTarget(const std::string& target);
    const std::vector<std::string>& getTargets() const;
};

class Parsing {
private:
    std::vector<Command> commands;
    Targets targets;

public:
    explicit Parsing(const Targets& targets);

    void addCommand(const std::string& name,
                    const std::vector<std::string>& Alias,
                    std::size_t nbArgs,
                    const std::string& description,
                    bool required,
                    bool immediate,
                    std::function<void(const std::vector<std::string>&)> fargs,
                    std::function<void()> fdevUser = nullptr);

    bool isPresent(const std::string& nameOrAlias) const;
    const Targets& getTargets() const;
    bool parser(const std::string& line);
};

class Help : public Command {
public:
    Help(const std::vector<Command>& commands, const Targets& targets);
    void afficherAide() const override;
};
