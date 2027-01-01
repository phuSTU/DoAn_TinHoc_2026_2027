#ifndef LOGGER_H
#define LOGGER_H

#include <string>

class Logger {
private:
    std::string logFilePath;
public:
    explicit Logger(const std::string& path = "data/activity.log.txt");
    void setPath(const std::string& path);
    void log(const std::string& level, const std::string& message) const;
};

#endif
