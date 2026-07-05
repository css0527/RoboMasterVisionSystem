#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <string>
#include <sstream>
#include <chrono>
#include <iomanip>

class Logger {
public:
    enum Level { DEBUG, INFO, WARNING, ERROR };

    static void log(Level level, const std::string& message);
    static void debug(const std::string& message);
    static void info(const std::string& message);
    static void warning(const std::string& message);
    static void error(const std::string& message);

private:
    static std::string levelToString(Level level);
    static std::string getCurrentTime();
};

#endif // LOGGER_HPP
