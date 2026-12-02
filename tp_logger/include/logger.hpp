#pragma once
#include <string>
#include <cstddef>

enum class LogLevel {
    SILENT  = 0,
    ERROR   = 1,
    WARNING = 2,
    INFO    = 3
};

// Maillon pour la fenêtre glissante
struct LogNode {
    std::string message;
    LogNode* next;
};

class Logger {
private:
    LogLevel minLevel;
    bool consoleEnabled;

    // Fenêtre glissante en liste chaînée
    LogNode* head;
    LogNode* tail;
    std::size_t count;
    std::size_t maxHistory;

    void addToHistory(const std::string& msg);
    std::string levelToString(LogLevel level) const;

public:
    Logger(LogLevel level = LogLevel::INFO, std::size_t maxHistory = 10, bool consoleEnabled = true);
    ~Logger();

    // Forme canonique de Coplien
    Logger(const Logger& rhs);
    Logger& operator=(const Logger& rhs);

    // Configuration
    void setLevel(LogLevel level);
    LogLevel getLevel() const;
    void enableConsole(bool enable);

    // Enregistrement des messages
    void log(LogLevel level, const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);

    // Fenêtre glissante
    std::size_t getHistorySize() const;
    const LogNode* getHistoryHead() const;
    void clearHistory();
    void printHistory() const;
};