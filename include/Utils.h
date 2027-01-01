#ifndef UTILS_H
#define UTILS_H

#include <string>

namespace Color {
    extern const char* RESET;
    extern const char* BOLD;
    extern const char* CYAN;
    extern const char* GREEN;
    extern const char* YELLOW;
    extern const char* RED;
    extern const char* BLUE;
    extern const char* MAGENTA;
    extern const char* DIM;
}

// Xử lý ngày tháng
bool isLeapYear(int y);
bool isValidDate(const std::string& date);
long long dateToDays(const std::string& date);
long long tinhTienPhat(const std::string& ngayHenTra, const std::string& ngayTraThucTe);
std::string getCurrentDate();       // YYYY-MM-DD
std::string getCurrentDateStamp();  // YYYY_MM_DD
std::string getCurrentTimestamp();  // YYYY-MM-DD HH:MM:SS

// Xử lý chuỗi & kiểm tra dữ liệu
std::string trim(const std::string& s);
std::string toLowerAscii(const std::string& s);
bool isDigitsOnly(const std::string& s);
bool isValidAuthorOrName(const std::string& s);
bool isValidEmail(const std::string& email);
bool isValidPhone(const std::string& sdt);
std::string truncateText(const std::string& s, size_t maxLen);
std::string formatCurrencyVND(long long amount);
std::string csvEscape(const std::string& field);

// Nhập dữ liệu console an toàn
int readIntInRange(const std::string& prompt, int minVal, int maxVal);
std::string readLineTrimmed(const std::string& prompt);
std::string readNonEmptyLine(const std::string& prompt, const std::string& errMsg);

// In giao diện
void printBanner();
void printSectionHeader(const std::string& title);
void printSuccess(const std::string& msg);
void printError(const std::string& msg);
void printWarning(const std::string& msg);
void printInfo(const std::string& msg);

#endif
