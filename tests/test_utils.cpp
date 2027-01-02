#include "Utils.h"
#include <iostream>
#include <string>

static int g_pass = 0;
static int g_fail = 0;

static void check(bool cond, const std::string& name) {
    if (cond) {
        std::cout << "[PASS] " << name << "\n";
        ++g_pass;
    } else {
        std::cout << "[FAIL] " << name << "\n";
        ++g_fail;
    }
}

int main() {
    std::cout << "=== TEST MODULE: UTILS (NGAY THANG, TIEN PHAT, VALIDATION, CHUOI) ===\n";

    // 1. Nam nhuan
    check(isLeapYear(2024), "Nam nhuan 2024 (chia het cho 4)");
    check(isLeapYear(2000), "Nam nhuan 2000 (chia het cho 400)");
    check(!isLeapYear(1900), "Nam 1900 khong phai nam nhuan");
    check(!isLeapYear(2026), "Nam 2026 khong phai nam nhuan");

    // 2. Kiem tra dinh dang ngay
    check(isValidDate("2024-02-29"), "Ngay hop le 2024-02-29");
    check(!isValidDate("2026-02-29"), "Tu choi 2026-02-29");
    check(!isValidDate("2026-04-31"), "Tu choi 2026-04-31");
    check(!isValidDate("2026-13-01"), "Tu choi thang 13");
    check(!isValidDate("2026-00-10"), "Tu choi thang 0");
    check(!isValidDate("2026-05-00"), "Tu choi ngay 0");
    check(!isValidDate("01-01-2026"), "Tu choi sai dinh dang DD-MM-YYYY");
    check(!isValidDate(""), "Tu choi chuoi rong");

    // 3. Tinh khoang cach ngay & qua giao thang/nam nhuan
    check(dateToDays("2026-11-02") - dateToDays("2026-10-30") == 3, "2026-10-30 den 2026-11-02 = 3 ngay");
    check(dateToDays("2024-03-01") - dateToDays("2024-02-28") == 2, "Qua thang 2 nam nhuan 2024 = 2 ngay");
    check(dateToDays("2026-03-01") - dateToDays("2026-02-28") == 1, "Qua thang 2 nam thuong 2026 = 1 ngay");
    check(dateToDays("2027-01-02") - dateToDays("2026-12-15") == 18, "Qua nam moi 2026-12-15 den 2027-01-02 = 18 ngay");

    // 4. Tinh tien phat qua han (5.000 VND / ngay)
    check(tinhTienPhat("2026-10-10", "2026-10-08") == 0, "Tra som -> phat 0 VND");
    check(tinhTienPhat("2026-10-10", "2026-10-10") == 0, "Tra dung han -> phat 0 VND");
    check(tinhTienPhat("2026-10-10", "2026-10-11") == 5000, "Tre 1 ngay -> phat 5.000 VND");
    check(tinhTienPhat("2026-10-30", "2026-11-02") == 15000, "M-11: Hen 2026-10-30 tra 2026-11-02 -> 15.000 VND");
    check(tinhTienPhat("2026-10-10", "2026-10-14") == 20000, "Tre 4 ngay -> phat 20.000 VND");
    check(tinhTienPhat("2026-12-15", "2027-01-02") == 90000, "PM031: Tre 18 ngay -> phat 90.000 VND");

    // 5. Validation email, sdt, digits, ten
    check(isValidEmail("minhanh@sv.edu.vn"), "Email hop le .edu.vn");
    check(isValidEmail("user.name+1@gmail.com"), "Email hop le co dau cham/cong");
    check(!isValidEmail("khongco-acong.com"), "Tu choi email thieu @");
    check(!isValidEmail("abc@"), "Tu choi email thieu domain");
    check(!isValidEmail("@gmail.com"), "Tu choi email thieu local-part");

    check(isValidPhone("0901000001"), "SDT 10 chu so hop le");
    check(!isValidPhone("090123"), "Tu choi SDT qua ngan");
    check(!isValidPhone("09012abc89"), "Tu choi SDT chua chu cai");
    check(!isValidPhone(""), "Tu choi SDT rong");

    check(isDigitsOnly("079200001001"), "CMND chi chua chu so");
    check(!isDigitsOnly("0792A001"), "Tu choi chuoi co ky tu chu");

    check(isValidAuthorOrName("Nguyen Van An"), "Ten tac gia hop le");
    check(!isValidAuthorOrName(""), "Tu choi ten rong");

    // 6. Xu ly chuoi & CSV escape
    check(trim("   Thu vien STU   ") == "Thu vien STU", "trim loai bo khoang trang hai dau");
    check(toLowerAscii("Lap Trinh C++") == "lap trinh c++", "toLowerAscii chuyen chu thuong");
    check(truncateText("Lap trinh C++ co ban va nang cao", 10).size() <= 10, "truncateText cat dung do dai");
    check(formatCurrencyVND(90000).find("90") != std::string::npos, "formatCurrencyVND hien thi so tien");
    check(csvEscape("Sach, \"C++\"") == "\"Sach, \"\"C++\"\"\"", "csvEscape xu ly dau phay va ngoac kep");

    // 7. Dinh dang ngay hien tai
    check(getCurrentDate().size() == 10, "getCurrentDate dinh dang YYYY-MM-DD");
    check(getCurrentDateStamp().size() == 10, "getCurrentDateStamp dinh dang YYYY_MM_DD");
    check(getCurrentTimestamp().size() == 19, "getCurrentTimestamp dinh dang YYYY-MM-DD HH:MM:SS");

    std::cout << "========================================\n";
    std::cout << "KET QUA test_utils: " << g_pass << " PASS | " << g_fail << " FAIL\n";
    return g_fail == 0 ? 0 : 1;
}
