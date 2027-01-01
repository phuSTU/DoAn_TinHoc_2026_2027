#include "Logger.h"
#include "Utils.h"
#include <fstream>

Logger::Logger(const std::string& path) : logFilePath(path) {}

void Logger::setPath(const std::string& path) {
    logFilePath = path;
}

void Logger::log(const std::string& level, const std::string& message) const {
    std::ofstream out(logFilePath, std::ios::app);
    if (!out) return;
    out << "[" << getCurrentTimestamp() << "] [" << level << "] " << message << "\n";
}
