#include "logger.hpp"
#include <iostream>

Logger::Logger(LogLevel level, std::size_t maxHistory, bool consoleEnabled)
    : minLevel(level),
      consoleEnabled(consoleEnabled),
      head(nullptr),
      tail(nullptr),
      count(0),
      maxHistory(maxHistory) {}

Logger::~Logger() {
    clearHistory();
}

Logger::Logger(const Logger& rhs)
    : minLevel(rhs.minLevel),
      consoleEnabled(rhs.consoleEnabled),
      head(nullptr),
      tail(nullptr),
      count(0),
      maxHistory(rhs.maxHistory) {
    LogNode* curr = rhs.head;
    while (curr != nullptr) {
        addToHistory(curr->message);
        curr = curr->next;
    }
}

Logger& Logger::operator=(const Logger& rhs) {
    if (this != &rhs) {
        clearHistory();
        minLevel = rhs.minLevel;
        consoleEnabled = rhs.consoleEnabled;
        maxHistory = rhs.maxHistory;

        LogNode* curr = rhs.head;
        while (curr != nullptr) {
            addToHistory(curr->message);
            curr = curr->next;
        }
    }
    return *this;
}

void Logger::setLevel(LogLevel level) {
    minLevel = level;
}

LogLevel Logger::getLevel() const {
    return minLevel;
}

void Logger::enableConsole(bool enable) {
    consoleEnabled = enable;
}

void Logger::addToHistory(const std::string& msg) {
    if (maxHistory == 0) return;

    // 1. Ajouter le nouveau message à la fin
    LogNode* node = new LogNode{msg, nullptr};
    if (tail == nullptr) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    ++count;

    // 2. Si on dépasse maxHistory, on supprime le plus vieux (tête)
    if (count > maxHistory) {
        LogNode* oldHead = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete oldHead;
        --count;
    }
}

std::string Logger::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::ERROR:   return "ERROR";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::INFO:    return "INFO";
        default:                return "SILENT";
    }
}

void Logger::log(LogLevel level, const std::string& message) {
    if (level == LogLevel::SILENT || level > minLevel) {
        return;
    }

    std::string formatted = "[" + levelToString(level) + "] " + message;

    // Sauvegarde dans la fenêtre glissante
    addToHistory(formatted);

    // Affichage console si activé
    if (consoleEnabled) {
        std::cout << formatted << '\n';
    }
}

void Logger::info(const std::string& message)    { log(LogLevel::INFO, message); }
void Logger::warning(const std::string& message) { log(LogLevel::WARNING, message); }
void Logger::error(const std::string& message)   { log(LogLevel::ERROR, message); }

std::size_t Logger::getHistorySize() const {
    return count;
}

const LogNode* Logger::getHistoryHead() const {
    return head;
}

void Logger::clearHistory() {
    LogNode* curr = head;
    while (curr != nullptr) {
        LogNode* toDelete = curr;
        curr = curr->next;
        delete toDelete;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

void Logger::printHistory() const {
    LogNode* curr = head;
    while (curr != nullptr) {
        std::cout << curr->message << '\n';
        curr = curr->next;
    }
}