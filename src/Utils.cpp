#include "Utils.h"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace Color {
    const char* RESET   = "\033[0m";
    const char* BOLD    = "\033[1m";
    const char* CYAN    = "\033[36m";
    const char* GREEN   = "\033[32m";
    const char* YELLOW  = "\033[33m";
    const char* RED     = "\033[31m";
    const char* BLUE    = "\033[34m";
    const char* MAGENTA = "\033[35m";
    const char* DIM     = "\033[2m";
}

namespace {
    tm getLocalTimeSafe(time_t now) {
        tm result{};
#ifdef _WIN32
        localtime_s(&result, &now);
#else
        localtime_r(&now, &result);
#endif
        return result;
    }
}

bool isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

bool isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(date[i]))) return false;
    }
    int y = std::stoi(date.substr(0, 4));
    int m = std::stoi(date.substr(5, 2));
    int d = std::stoi(date.substr(8, 2));
    if (y < 1900 || y > 2100 || m < 1 || m > 12 || d < 1) return false;
    static const int daysInMonth[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int maxDay = daysInMonth[m - 1];
    if (m == 2 && isLeapYear(y)) maxDay = 29;
    return d <= maxDay;
}

// Chuyển đổi ngày Gregorian (YYYY-MM-DD) sang Julian Day Number để trừ ngày chính xác
long long dateToDays(const std::string& date) {
    int y = std::stoi(date.substr(0, 4));
    int m = std::stoi(date.substr(5, 2));
    int d = std::stoi(date.substr(8, 2));
    int a = (14 - m) / 12;
    long long y2 = static_cast<long long>(y) + 4800 - a;
    int m2 = m + 12 * a - 3;
    return d + (153LL * m2 + 2) / 5 + 365LL * y2 + y2 / 4 - y2 / 100 + y2 / 400 - 32045;
}

long long tinhTienPhat(const std::string& ngayHenTra, const std::string& ngayTraThucTe) {
    if (!isValidDate(ngayHenTra) || !isValidDate(ngayTraThucTe)) return 0;
    long long soNgayTre = dateToDays(ngayTraThucTe) - dateToDays(ngayHenTra);
    if (soNgayTre > 0) return soNgayTre * 5000LL; // 5.000 VND / ngày trễ
    return 0;
}

std::string getCurrentDate() {
    tm ltm = getLocalTimeSafe(std::time(nullptr));
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(4) << (1900 + ltm.tm_year) << "-"
        << std::setw(2) << (1 + ltm.tm_mon) << "-"
        << std::setw(2) << ltm.tm_mday;
    return oss.str();
}

std::string getCurrentDateStamp() {
    tm ltm = getLocalTimeSafe(std::time(nullptr));
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(4) << (1900 + ltm.tm_year) << "_"
        << std::setw(2) << (1 + ltm.tm_mon) << "_"
        << std::setw(2) << ltm.tm_mday;
    return oss.str();
}

std::string getCurrentTimestamp() {
    tm ltm = getLocalTimeSafe(std::time(nullptr));
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(4) << (1900 + ltm.tm_year) << "-"
        << std::setw(2) << (1 + ltm.tm_mon) << "-"
        << std::setw(2) << ltm.tm_mday << " "
        << std::setw(2) << ltm.tm_hour << ":"
        << std::setw(2) << ltm.tm_min << ":"
        << std::setw(2) << ltm.tm_sec;
    return oss.str();
}

std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    return s.substr(start, end - start);
}

std::string toLowerAscii(const std::string& s) {
    std::string out = s;
    for (char& c : out) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (uc >= 'A' && uc <= 'Z') c = static_cast<char>(uc + 32);
    }
    return out;
}

bool isDigitsOnly(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

bool isValidAuthorOrName(const std::string& s) {
    std::string t = trim(s);
    if (t.empty()) return false;
    for (char c : t) {
        if (std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

bool isValidEmail(const std::string& email) {
    std::string e = trim(email);
    size_t at = e.find('@');
    if (at == std::string::npos || at == 0 || at + 1 >= e.size()) return false;
    size_t dot = e.find('.', at + 1);
    return dot != std::string::npos && dot > at + 1 && dot + 1 < e.size();
}

bool isValidPhone(const std::string& sdt) {
    return sdt.size() == 10 && isDigitsOnly(sdt);
}

std::string truncateText(const std::string& s, size_t maxLen) {
    if (s.size() <= maxLen) return s;
    if (maxLen <= 3) return s.substr(0, maxLen);
    return s.substr(0, maxLen - 3) + "...";
}

std::string formatCurrencyVND(long long amount) {
    bool neg = amount < 0;
    std::string digits = std::to_string(neg ? -amount : amount);
    std::string out;
    int cnt = 0;
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
        if (cnt > 0 && cnt % 3 == 0) out.push_back('.');
        out.push_back(digits[i]);
        ++cnt;
    }
    if (neg) out.push_back('-');
    std::reverse(out.begin(), out.end());
    return out + " VND";
}

std::string csvEscape(const std::string& field) {
    bool needQuotes = false;
    for (char c : field) {
        if (c == ',' || c == '"' || c == '\n' || c == '\r') {
            needQuotes = true;
            break;
        }
    }
    if (!needQuotes) return field;
    std::string out = "\"";
    for (char c : field) {
        if (c == '"') out += "\"\"";
        else out.push_back(c);
    }
    out.push_back('"');
    return out;
}

int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return minVal;
        line = trim(line);
        if (line.empty()) {
            printError("Khong duoc de trong. Vui long nhap so!");
            continue;
        }
        try {
            size_t pos = 0;
            int val = std::stoi(line, &pos);
            if (pos != line.size()) {
                printError("Vui long chi nhap so nguyen!");
                continue;
            }
            if (val < minVal || val > maxVal) {
                printError("Gia tri phai nam trong khoang [" + std::to_string(minVal) + " - " + std::to_string(maxVal) + "]!");
                continue;
            }
            return val;
        } catch (...) {
            printError("So khong hop le! Vui long nhap lai.");
        }
    }
}

std::string readLineTrimmed(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return trim(line);
}

std::string readNonEmptyLine(const std::string& prompt, const std::string& errMsg) {
    while (true) {
        std::string val = readLineTrimmed(prompt);
        if (!val.empty()) return val;
        printError(errMsg);
    }
}

void printBanner() {
    std::cout << Color::CYAN << Color::BOLD;
    std::cout << "====================================================================\n";
    std::cout << "  _     ___ ____  ____      _    ______   __  __  __ ____ __  __ \n";
    std::cout << " | |   |_ _| __ )|  _ \\    / \\  |  _ \\ \\ / / |  \\/  |/ ___|  \\/  |\n";
    std::cout << " | |    | ||  _ \\| |_) |  / _ \\ | |_) \\ V /  | |\\/| | |  _| |\\/| |\n";
    std::cout << " | |___ | || |_) |  _ <  / ___ \\|  _ < | |   | |  | | |_| | |  | |\n";
    std::cout << " |_____|___|____/|_| \\_\\/_/   \\_\\_| \\_\\|_|   |_|  |_|\\____|_|  |_|\n";
    std::cout << "        HE THONG QUAN LY THU VIEN - C++17 (CTDL & GIAI THUAT)      \n";
    std::cout << "====================================================================\n";
    std::cout << Color::RESET;
}

void printSectionHeader(const std::string& title) {
    std::cout << "\n" << Color::BLUE << Color::BOLD
              << "+-- " << title << " ";
    int pad = 60 - static_cast<int>(title.size());
    for (int i = 0; i < pad; ++i) std::cout << "-";
    std::cout << "+\n" << Color::RESET;
}

void printSuccess(const std::string& msg) {
    std::cout << Color::GREEN << "[OK] " << msg << Color::RESET << "\n";
}

void printError(const std::string& msg) {
    std::cout << Color::RED << "[LOI] " << msg << Color::RESET << "\n";
}

void printWarning(const std::string& msg) {
    std::cout << Color::YELLOW << "[CANH BAO] " << msg << Color::RESET << "\n";
}

void printInfo(const std::string& msg) {
    std::cout << Color::CYAN << "[INFO] " << msg << Color::RESET << "\n";
}
