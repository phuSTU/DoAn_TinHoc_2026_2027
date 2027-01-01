#include "LibraryManager.h"
#include "Utils.h"
#include <algorithm>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <vector>

namespace {
    const int MAX_ACTIVE_LOANS_PER_READER = 3;

    std::string roleToString(UserRole r) {
        switch (r) {
            case UserRole::ADMIN:   return "Admin";
            case UserRole::THU_THU: return "Thu thu";
            case UserRole::DOC_GIA: return "Doc gia";
        }
        return "Doc gia";
    }

    bool copyBinaryFile(const std::string& src, const std::string& dest) {
        std::ifstream in(src, std::ios::binary);
        if (!in) return false;
        std::ofstream out(dest, std::ios::binary | std::ios::trunc);
        if (!out) return false;
        out << in.rdbuf();
        return static_cast<bool>(out);
    }
}

LibraryManager::LibraryManager(const std::string& baseDataDir)
    : logger(baseDataDir + "/activity.log.txt"),
      dataDir(baseDataDir),
      fileSach(baseDataDir + "/sach.dat"),
      fileDocGia(baseDataDir + "/docgia.dat"),
      filePhieuMuon(baseDataDir + "/phieumuon.dat"),
      fileLichSu(baseDataDir + "/lichsu.dat") {}

void LibraryManager::syncBookIndexes() {
    std::vector<Sach> allBooks = avlSach.getAllInOrder();
    bstSach.rebuildFromList(allBooks);
    trieSach.rebuildFromList(allBooks);
    graphSach.buildFromBooks(allBooks);
}

void LibraryManager::autoSaveIfDirty() {
    if (dirty) {
        saveData();
        dirty = false;
    }
}

bool LibraryManager::login() {
    printSectionHeader("DANG NHAP HE THONG (PHAN QUYEN)");
    std::cout << "Tai khoan demo: " << Color::BOLD << "admin/admin123" << Color::RESET
              << " | " << Color::BOLD << "thuthu/thuthu123" << Color::RESET
              << " | " << Color::BOLD << "docgia/docgia123" << Color::RESET << "\n";
    std::cout << "1. Dang nhap bang tai khoan\n";
    std::cout << "2. Vao nhanh voi quyen Doc gia (chi tra cuu & goi y)\n";
    std::cout << "0. Thoat\n";
    int opt = readIntInRange("Chon: ", 0, 2);
    if (opt == 0) return false;
    if (opt == 2) {
        currentRole = UserRole::DOC_GIA;
        currentUser = "khach";
        logger.log("INFO", "Dang nhap nhanh voi quyen Doc gia");
        printSuccess("Dang nhap voi quyen Doc gia.");
        return true;
    }

    for (int attempt = 1; attempt <= 3; ++attempt) {
        std::string user = readLineTrimmed("Ten dang nhap: ");
        std::string pass = readLineTrimmed("Mat khau: ");
        if (user == "admin" && pass == "admin123") {
            currentRole = UserRole::ADMIN;
            currentUser = user;
            logger.log("INFO", "Dang nhap Admin thanh cong");
            printSuccess("Xin chao Admin!");
            return true;
        }
        if (user == "thuthu" && pass == "thuthu123") {
            currentRole = UserRole::THU_THU;
            currentUser = user;
            logger.log("INFO", "Dang nhap Thu thu thanh cong");
            printSuccess("Xin chao Thu thu!");
            return true;
        }
        if (user == "docgia" && pass == "docgia123") {
            currentRole = UserRole::DOC_GIA;
            currentUser = user;
            logger.log("INFO", "Dang nhap Doc gia thanh cong");
            printSuccess("Xin chao Doc gia!");
            return true;
        }
        printError("Sai tai khoan hoac mat khau! Con " + std::to_string(3 - attempt) + " lan thu.");
    }
    return false;
}

void LibraryManager::run() {
    printBanner();
    loadData();
    if (!login()) {
        printInfo("Da thoat chuong trinh.");
        return;
    }

    int choice = -1;
    do {
        printSectionHeader("MENU CHINH [" + roleToString(currentRole) + ": " + currentUser + "]");
        std::cout << "1. Quan ly sach \n";
        std::cout << "2. Quan ly doc gia \n";
        std::cout << "3. Quan ly muon - tra & lich su \n";
        std::cout << "4. Thong ke, bao cao & goi y \n";
        std::cout << "5. Tim kiem nhanh & so sanh hieu nang \n";
        std::cout << "6. Sao luu du lieu  \n";
        std::cout << "7. Luu du lieu \n";
        std::cout << "0. Thoat\n";
        choice = readIntInRange("Chon chuc nang: ", 0, 7);

        switch (choice) {
            case 1: menuQuanLySach(); break;
            case 2:
                if (currentRole == UserRole::DOC_GIA) {
                    printWarning("Quyen Doc gia khong duoc phep quan ly doc gia!");
                } else {
                    menuQuanLyDocGia();
                }
                break;
            case 3:
                if (currentRole == UserRole::DOC_GIA) {
                    printWarning("Quyen Doc gia khong duoc phep lap/tra phieu muon!");
                } else {
                    menuMuonTraSach();
                }
                break;
            case 4: menuThongKe(); break;
            case 5: menuDemoTrie(); break;
            case 6:
                if (currentRole == UserRole::DOC_GIA) {
                    printWarning("Chi Admin/Thu thu moi duoc backup du lieu!");
                } else {
                    autoSaveIfDirty();
                    backupData();
                }
                break;
            case 7:
                saveData();
                dirty = false;
                break;
            case 0:
                saveData();
                logger.log("INFO", "Thoat chuong trinh, da luu du lieu");
                printSuccess("Tam biet! Hen gap lai.");
                break;
        }
    } while (choice != 0);
}

// ==================== 1. QUẢN LÝ SÁCH ====================
void LibraryManager::themSach() {
    printSectionHeader("THEM SACH MOI");
    Sach s;
    while (true) {
        s.isbn = readNonEmptyLine("ISBN: ", "ISBN khong duoc de trong!");
        if (avlSach.search(s.isbn) != nullptr) {
            printError("Ma ISBN '" + s.isbn + "' da ton tai! Vui long nhap ma khac.");
            continue;
        }
        break;
    }
    s.tenSach = readNonEmptyLine("Ten sach: ", "Ten sach khong duoc de trong!");
    s.theLoai = readNonEmptyLine("The loai: ", "The loai khong duoc de trong!");
    while (true) {
        s.tacGia = readNonEmptyLine("Tac gia: ", "Tac gia khong duoc de trong!");
        if (isValidAuthorOrName(s.tacGia)) break;
        printError("Ten tac gia khong duoc chua chu so!");
    }
    s.namXuatBan = readIntInRange("Nam xuat ban (1900-2026): ", 1900, 2026);
    s.soLuong = readIntInRange("So luong (>= 0): ", 0, 10000);

    if (avlSach.insert(s)) {
        bstSach.insert(s);
        trieSach.insert(s);
        graphSach.buildFromBooks(avlSach.getAllInOrder());
        dirty = true;
        autoSaveIfDirty();
        logger.log("ADD_BOOK", "Them sach ISBN=" + s.isbn + " Ten=" + s.tenSach);
        printSuccess("Da them sach thanh cong!");
    }
}

void LibraryManager::suaSach() {
    printSectionHeader("SUA THONG TIN SACH");
    std::string isbn = readNonEmptyLine("Nhap ISBN sach can sua: ", "ISBN khong duoc de trong!");
    Sach* s = avlSach.search(isbn);
    if (!s) {
        printError("Khong tim thay sach co ISBN '" + isbn + "'!");
        return;
    }
    bool changedIndex = false;
    int choice = -1;
    do {
        std::cout << "\nDang sua: " << Color::BOLD << s->tenSach << Color::RESET
                  << " (ISBN: " << s->isbn << ")\n";
        std::cout << "1. Ten sach [" << s->tenSach << "]\n";
        std::cout << "2. The loai [" << s->theLoai << "]\n";
        std::cout << "3. Tac gia [" << s->tacGia << "]\n";
        std::cout << "4. Nam XB [" << s->namXuatBan << "]\n";
        std::cout << "5. So luong [" << s->soLuong << "]\n";
        std::cout << "0. Hoan tat sua\n";
        choice = readIntInRange("Chon muc can sua: ", 0, 5);
        switch (choice) {
            case 1:
                trieSach.remove(s->tenSach, s->isbn);
                s->tenSach = readNonEmptyLine("Ten sach moi: ", "Ten sach khong duoc de trong!");
                changedIndex = true;
                break;
            case 2:
                s->theLoai = readNonEmptyLine("The loai moi: ", "The loai khong duoc de trong!");
                changedIndex = true;
                break;
            case 3:
                while (true) {
                    std::string tg = readNonEmptyLine("Tac gia moi: ", "Tac gia khong duoc de trong!");
                    if (isValidAuthorOrName(tg)) { s->tacGia = tg; break; }
                    printError("Ten tac gia khong duoc chua chu so!");
                }
                break;
            case 4:
                s->namXuatBan = readIntInRange("Nam XB moi (1900-2026): ", 1900, 2026);
                break;
            case 5:
                s->soLuong = readIntInRange("So luong moi (>= 0): ", 0, 10000);
                break;
            case 0: break;
        }
    } while (choice != 0);

    if (changedIndex) syncBookIndexes();
    dirty = true;
    autoSaveIfDirty();
    logger.log("EDIT_BOOK", "Cap nhat sach ISBN=" + s->isbn);
    printSuccess("Da cap nhat thong tin sach!");
}

void LibraryManager::xoaSach() {
    printSectionHeader("XOA SACH");
    std::string isbn = readNonEmptyLine("Nhap ISBN sach can xoa: ", "ISBN khong duoc de trong!");
    Sach* s = avlSach.search(isbn);
    if (!s) {
        printError("Khong tim thay sach co ISBN '" + isbn + "'!");
        return;
    }
    if (dsPhieuMuon.hasActiveLoanForBook(isbn)) {
        printError("Khong the xoa! Sach nay dang co phieu muon chua tra.");
        return;
    }
    std::string titleCopy = s->tenSach;
    if (avlSach.remove(isbn)) {
        trieSach.remove(titleCopy, isbn);
        syncBookIndexes();
        dirty = true;
        autoSaveIfDirty();
        logger.log("DEL_BOOK", "Xoa sach ISBN=" + isbn);
        printSuccess("Da xoa sach co ISBN '" + isbn + "'!");
    }
}

void LibraryManager::timSachTheoISBN() const {
    std::string isbn = readNonEmptyLine("Nhap ISBN can tim: ", "ISBN khong duoc de trong!");
    Sach* s = avlSach.search(isbn);
    if (!s) {
        printError("Khong tim thay sach co ISBN '" + isbn + "'!");
        return;
    }
    printSuccess("Tim thay sach:");
    std::cout << "  ISBN      : " << s->isbn << "\n"
              << "  Ten sach  : " << s->tenSach << "\n"
              << "  Tac gia   : " << s->tacGia << "\n"
              << "  The loai  : " << s->theLoai << "\n"
              << "  Nam XB    : " << s->namXuatBan << "\n"
              << "  So luong  : " << s->soLuong << "\n";
}

void LibraryManager::timSachTheoTienToTrie() const {
    std::string prefix = readNonEmptyLine("Nhap tien to ten sach (Trie autocomplete): ", "Tien to khong duoc de trong!");
    printSectionHeader("KET QUA AUTOCOMPLETE (CAY TRIE)");
    trieSach.printAutocomplete(prefix, 20);
}

void LibraryManager::importBooksFromText(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        printError("Khong mo duoc file import: " + path);
        return;
    }
    // Định dạng mỗi dòng: ISBN|TenSach|TheLoai|TacGia|NamXB|SoLuong
    std::string line;
    int added = 0, skipped = 0;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        std::stringstream ss(line);
        std::string parts[6];
        bool ok = true;
        for (int i = 0; i < 6; ++i) {
            if (!std::getline(ss, parts[i], '|')) { ok = false; break; }
            parts[i] = trim(parts[i]);
        }
        if (!ok || parts[0].empty() || parts[1].empty()) {
            ++skipped;
            continue;
        }
        try {
            Sach s;
            s.isbn = parts[0];
            s.tenSach = parts[1];
            s.theLoai = parts[2];
            s.tacGia = parts[3];
            s.namXuatBan = std::stoi(parts[4]);
            s.soLuong = std::stoi(parts[5]);
            if (s.soLuong < 0 || s.namXuatBan < 1900 || s.namXuatBan > 2026) {
                ++skipped;
                continue;
            }
            if (avlSach.insert(s)) ++added;
            else ++skipped;
        } catch (...) {
            ++skipped;
        }
    }
    if (added > 0) {
        syncBookIndexes();
        dirty = true;
        autoSaveIfDirty();
        logger.log("IMPORT", "Import " + std::to_string(added) + " sach tu " + path);
    }
    printSuccess("Import hoan tat: da them " + std::to_string(added) + " sach, bo qua " + std::to_string(skipped) + " dong.");
}

void LibraryManager::exportBooksToText(const std::string& path) const {
    std::ofstream out(path, std::ios::trunc);
    if (!out) {
        printError("Khong tao duoc file export: " + path);
        return;
    }
    out << "# Dinh dang: ISBN|TenSach|TheLoai|TacGia|NamXB|SoLuong\n";
    for (const auto& s : avlSach.getAllInOrder()) {
        out << s.isbn << "|" << s.tenSach << "|" << s.theLoai << "|"
            << s.tacGia << "|" << s.namXuatBan << "|" << s.soLuong << "\n";
    }
    logger.log("EXPORT", "Export danh muc sach ra " + path);
    printSuccess("Da xuat danh muc sach ra file '" + path + "'!");
}

void LibraryManager::menuQuanLySach() {
    int choice = -1;
    do {
        printSectionHeader("QUAN LY SACH");
        std::cout << "1. Them sach\n";
        std::cout << "2. Tim sach theo ISBN \n";
        std::cout << "3. In danh muc sap xep theo ISBN \n";
        std::cout << "4. In danh muc sap xep theo TEN \n";
        std::cout << "5. Tim sach theo tien to ten \n";
        std::cout << "6. Sua thong tin sach\n";
        std::cout << "7. Xoa sach\n";
        std::cout << "8. Import danh muc sach tu file .txt\n";
        std::cout << "9. Export danh muc sach ra file .txt\n";
        std::cout << "0. Quay lai\n";
        choice = readIntInRange("Chon: ", 0, 9);

        bool canWrite = (currentRole != UserRole::DOC_GIA);
        switch (choice) {
            case 1: canWrite ? themSach() : printWarning("Quyen Doc gia khong duoc them sach!"); break;
            case 2: timSachTheoISBN(); break;
            case 3: printSectionHeader("DANH MUC SACH THEO ISBN (AVL)"); avlSach.printInOrderByISBN(); break;
            case 4: printSectionHeader("DANH MUC SACH THEO TEN (BST)"); bstSach.printInOrderByName(); break;
            case 5: timSachTheoTienToTrie(); break;
            case 6: canWrite ? suaSach() : printWarning("Quyen Doc gia khong duoc sua sach!"); break;
            case 7: canWrite ? xoaSach() : printWarning("Quyen Doc gia khong duoc xoa sach!"); break;
            case 8:
                if (!canWrite) printWarning("Quyen Doc gia khong duoc import sach!");
                else {
                    std::string p = readLineTrimmed("Nhap duong dan file (Enter = data/books_import_sample.txt): ");
                    if (p.empty()) p = dataDir + "/books_import_sample.txt";
                    importBooksFromText(p);
                }
                break;
            case 9: {
                std::string p = readLineTrimmed("Nhap duong dan file xuat (Enter = data/sach_export.txt): ");
                if (p.empty()) p = dataDir + "/sach_export.txt";
                exportBooksToText(p);
                break;
            }
            case 0: break;
        }
    } while (choice != 0);
}

// ==================== 2. QUẢN LÝ ĐỘC GIẢ ====================
void LibraryManager::themDocGia() {
    printSectionHeader("THEM DOC GIA MOI");
    DocGia d;
    while (true) {
        d.cmnd = readNonEmptyLine("CMND/CCCD (9-12 chu so): ", "CMND khong duoc de trong!");
        if (!isDigitsOnly(d.cmnd) || d.cmnd.size() < 9 || d.cmnd.size() > 12) {
            printError("CMND/CCCD phai gom 9-12 chu so!");
            continue;
        }
        if (hashDocGia.search(d.cmnd) != nullptr) {
            printError("CMND/CCCD nay da ton tai trong he thong!");
            continue;
        }
        break;
    }
    while (true) {
        d.hoTen = readNonEmptyLine("Ho ten: ", "Ho ten khong duoc de trong!");
        if (isValidAuthorOrName(d.hoTen)) break;
        printError("Ho ten khong duoc chua chu so!");
    }
    while (true) {
        d.email = readNonEmptyLine("Email: ", "Email khong duoc de trong!");
        if (isValidEmail(d.email)) break;
        printError("Email khong hop le (vi du: ten@gmail.com)!");
    }
    while (true) {
        d.sdt = readNonEmptyLine("So dien thoai (10 chu so): ", "SDT khong duoc de trong!");
        if (isValidPhone(d.sdt)) break;
        printError("SDT phai gom dung 10 chu so!");
    }
    d.loaiThe = readNonEmptyLine("Loai the (Sinh vien / Giang vien / VIP / Pho thong): ", "Loai the khong duoc de trong!");

    hashDocGia.insertOrUpdate(d);
    dirty = true;
    autoSaveIfDirty();
    logger.log("ADD_READER", "Them doc gia CMND=" + d.cmnd + " Ten=" + d.hoTen);
    printSuccess("Da them doc gia thanh cong!");
}

void LibraryManager::suaDocGia() {
    printSectionHeader("SUA THONG TIN DOC GIA");
    std::string cmnd = readNonEmptyLine("Nhap CMND doc gia can sua: ", "CMND khong duoc de trong!");
    DocGia* d = hashDocGia.search(cmnd);
    if (!d) {
        printError("Khong tim thay doc gia co CMND '" + cmnd + "'!");
        return;
    }
    int choice = -1;
    do {
        std::cout << "\nDang sua: " << Color::BOLD << d->hoTen << Color::RESET << " (" << d->cmnd << ")\n";
        std::cout << "1. Ho ten [" << d->hoTen << "]\n";
        std::cout << "2. Email [" << d->email << "]\n";
        std::cout << "3. SDT [" << d->sdt << "]\n";
        std::cout << "4. Loai the [" << d->loaiThe << "]\n";
        std::cout << "0. Hoan tat\n";
        choice = readIntInRange("Chon muc can sua: ", 0, 4);
        switch (choice) {
            case 1:
                while (true) {
                    std::string v = readNonEmptyLine("Ho ten moi: ", "Ho ten khong duoc de trong!");
                    if (isValidAuthorOrName(v)) { d->hoTen = v; break; }
                    printError("Ho ten khong duoc chua chu so!");
                }
                break;
            case 2:
                while (true) {
                    std::string v = readNonEmptyLine("Email moi: ", "Email khong duoc de trong!");
                    if (isValidEmail(v)) { d->email = v; break; }
                    printError("Email khong hop le!");
                }
                break;
            case 3:
                while (true) {
                    std::string v = readNonEmptyLine("SDT moi (10 so): ", "SDT khong duoc de trong!");
                    if (isValidPhone(v)) { d->sdt = v; break; }
                    printError("SDT phai gom dung 10 chu so!");
                }
                break;
            case 4:
                d->loaiThe = readNonEmptyLine("Loai the moi: ", "Loai the khong duoc de trong!");
                break;
            case 0: break;
        }
    } while (choice != 0);

    dirty = true;
    autoSaveIfDirty();
    logger.log("EDIT_READER", "Cap nhat doc gia CMND=" + d->cmnd);
    printSuccess("Da cap nhat thong tin doc gia!");
}

void LibraryManager::xoaDocGia() {
    std::string cmnd = readNonEmptyLine("Nhap CMND doc gia can xoa: ", "CMND khong duoc de trong!");
    if (dsPhieuMuon.hasActiveLoanForReader(cmnd)) {
        printError("Khong the xoa! Doc gia nay dang co sach chua tra.");
        return;
    }
    if (hashDocGia.remove(cmnd)) {
        dirty = true;
        autoSaveIfDirty();
        logger.log("DEL_READER", "Xoa doc gia CMND=" + cmnd);
        printSuccess("Da xoa doc gia thanh cong!");
    } else {
        printError("Khong tim thay doc gia co CMND '" + cmnd + "'!");
    }
}

void LibraryManager::timDocGiaTheoCMND() const {
    std::string cmnd = readNonEmptyLine("Nhap CMND can tim: ", "CMND khong duoc de trong!");
    int probes = 0;
    DocGia* d = hashDocGia.search(cmnd, &probes);
    if (!d) {
        printError("Khong tim thay doc gia co CMND '" + cmnd + "'!");
        return;
    }
    printSuccess("Tim thay doc gia (so buoc do bucket Hash: " + std::to_string(probes) + "):");
    std::cout << "  CMND      : " << d->cmnd << "\n"
              << "  Ho ten    : " << d->hoTen << "\n"
              << "  Email     : " << d->email << "\n"
              << "  SDT       : " << d->sdt << "\n"
              << "  Loai the  : " << d->loaiThe << "\n";
}

void LibraryManager::thongKeDocGiaTheoLoaiThe() const {
    std::map<std::string, int> counts;
    for (const auto& d : hashDocGia.getAll()) counts[d.loaiThe]++;
    if (counts.empty()) {
        printWarning("Chua co doc gia nao trong he thong!");
        return;
    }
    printSectionHeader("THONG KE DOC GIA THEO LOAI THE");
    std::cout << Color::BOLD << std::left << std::setw(24) << "Loai the"
              << std::right << std::setw(12) << "So luong" << Color::RESET << "\n";
    std::cout << std::string(36, '-') << "\n";
    for (const auto& kv : counts) {
        std::cout << std::left << std::setw(24) << kv.first
                  << std::right << std::setw(12) << kv.second << "\n";
    }
}

void LibraryManager::menuQuanLyDocGia() {
    int choice = -1;
    do {
        printSectionHeader("QUAN LY DOC GIA");
        std::cout << "1. Them doc gia\n";
        std::cout << "2. Tim doc gia theo CMND\n";
        std::cout << "3. In tat ca doc gia & thong ke bucket\n";
        std::cout << "4. Sua thong tin doc gia\n";
        std::cout << "5. Xoa doc gia\n";
        std::cout << "6. Thong ke doc gia theo loai the\n";
        std::cout << "0. Quay lai\n";
        choice = readIntInRange("Chon: ", 0, 6);
        switch (choice) {
            case 1: themDocGia(); break;
            case 2: timDocGiaTheoCMND(); break;
            case 3: printSectionHeader("DANH SACH DOC GIA"); hashDocGia.printAll(); break;
            case 4: suaDocGia(); break;
            case 5: xoaDocGia(); break;
            case 6: thongKeDocGiaTheoLoaiThe(); break;
            case 0: break;
        }
    } while (choice != 0);
}

// ==================== 3. MƯỢN - TRẢ SÁCH ====================
void LibraryManager::lapPhieuMuon() {
    printSectionHeader("LAP PHIEU MUON SACH");
    PhieuMuon p;
    p.maPhieu = readNonEmptyLine("Ma phieu: ", "Ma phieu khong duoc de trong!");
    if (dsPhieuMuon.findById(p.maPhieu) != nullptr) {
        printError("Ma phieu '" + p.maPhieu + "' da ton tai!");
        return;
    }

    p.cmnd = readNonEmptyLine("CMND doc gia: ", "CMND khong duoc de trong!");
    if (!hashDocGia.search(p.cmnd)) {
        printError("Doc gia co CMND '" + p.cmnd + "' khong ton tai!");
        return;
    }

    std::string today = getCurrentDate();
    if (dsPhieuMuon.hasOverdueByReader(p.cmnd, today)) {
        printError("Doc gia dang co sach QUA HAN chua tra! Khong duoc muon them.");
        return;
    }

    int active = dsPhieuMuon.countActiveByReader(p.cmnd);
    if (active >= MAX_ACTIVE_LOANS_PER_READER) {
        printError("Doc gia da muon " + std::to_string(active) + "/" + std::to_string(MAX_ACTIVE_LOANS_PER_READER) + " cuon. Khong the muon them!");
        return;
    }

    p.isbn = readNonEmptyLine("ISBN sach muon: ", "ISBN khong duoc de trong!");
    Sach* sach = avlSach.search(p.isbn);
    if (!sach) {
        printError("Sach co ISBN '" + p.isbn + "' khong ton tai!");
        return;
    }
    if (sach->soLuong <= 0) {
        printError("Sach nay da duoc muon het!");
        return;
    }

    while (true) {
        p.ngayMuon = readLineTrimmed("Ngay muon (YYYY-MM-DD, Enter = hom nay " + today + "): ");
        if (p.ngayMuon.empty()) p.ngayMuon = today;
        if (isValidDate(p.ngayMuon)) break;
        printError("Ngay muon khong hop le!");
    }
    while (true) {
        p.ngayHenTra = readNonEmptyLine("Ngay hen tra (YYYY-MM-DD): ", "Ngay hen tra khong duoc de trong!");
        if (!isValidDate(p.ngayHenTra)) {
            printError("Ngay hen tra khong hop le!");
        } else if (dateToDays(p.ngayHenTra) <= dateToDays(p.ngayMuon)) {
            printError("Han tra phai sau ngay muon!");
        } else {
            break;
        }
    }

    p.daTra = false;
    p.tienPhat = 0;
    p.ngayTraThucTe = "";

    dsPhieuMuon.append(p);
    lichSuGiaoDich.push_back(p);
    sach->soLuong--;
    syncBookIndexes();
    dirty = true;
    autoSaveIfDirty();
    logger.log("BORROW", "Phieu=" + p.maPhieu + " CMND=" + p.cmnd + " ISBN=" + p.isbn);
    printSuccess("Lap phieu muon thanh cong! So luong con lai: " + std::to_string(sach->soLuong));
}

void LibraryManager::traSach() {
    printSectionHeader("TRA SACH");
    std::string maPhieu = readNonEmptyLine("Nhap ma phieu can tra: ", "Ma phieu khong duoc de trong!");
    PhieuMuon* p = dsPhieuMuon.findById(maPhieu);
    if (!p) {
        printError("Khong tim thay ma phieu '" + maPhieu + "'!");
        return;
    }
    if (p->daTra) {
        printWarning("Phieu nay da duoc tra truoc do!");
        return;
    }

    std::string today = getCurrentDate();
    std::string ngayTra;
    while (true) {
        ngayTra = readLineTrimmed("Ngay tra thuc te (YYYY-MM-DD, Enter = hom nay " + today + "): ");
        if (ngayTra.empty()) ngayTra = today;
        if (!isValidDate(ngayTra)) {
            printError("Ngay tra khong hop le!");
        } else if (dateToDays(ngayTra) < dateToDays(p->ngayMuon)) {
            printError("Ngay tra khong duoc truoc ngay muon!");
        } else {
            break;
        }
    }

    long long fine = 0;
    if (dsPhieuMuon.returnBook(maPhieu, ngayTra, fine)) {
        lichSuGiaoDich.push_back(*p);
        Sach* sach = avlSach.search(p->isbn);
        if (sach) sach->soLuong++;
        syncBookIndexes();
        dirty = true;
        autoSaveIfDirty();
        logger.log("RETURN", "Phieu=" + maPhieu + " Phat=" + std::to_string(fine));
        printSuccess("Tra sach thanh cong! Tien phat: " + formatCurrencyVND(fine));
    }
}

void LibraryManager::menuMuonTraSach() {
    int choice = -1;
    do {
        printSectionHeader("QUAN LY MUON - TRA SACH");
        std::cout << "1. Lap phieu muon\n";
        std::cout << "2. Tra sach & tinh tien phat qua han\n";
        std::cout << "3. Danh sach phieu dang muon\n";
        std::cout << "4. Lich su phieu da tra\n";
        std::cout << "5. Lich su giao dich \n";
        std::cout << "0. Quay lai\n";
        choice = readIntInRange("Chon: ", 0, 5);
        switch (choice) {
            case 1: lapPhieuMuon(); break;
            case 2: traSach(); break;
            case 3: printSectionHeader("PHIEU DANG MUON"); dsPhieuMuon.printActive(); break;
            case 4: printSectionHeader("PHIEU DA TRA"); dsPhieuMuon.printReturned(); break;
            case 5: printSectionHeader("LICH SU GIAO DICH (DYNAMIC ARRAY)"); lichSuGiaoDich.printHistory(25); break;
            case 0: break;
        }
    } while (choice != 0);
}

// ==================== 4. THỐNG KÊ, BÁO CÁO & GỢI Ý ====================
void LibraryManager::thongKeTopSach() const {
    auto dsPhieu = dsPhieuMuon.getAll();
    if (dsPhieu.empty()) { printWarning("Chua co phieu muon nao!"); return; }
    std::map<std::string, int> counts;
    for (const auto& p : dsPhieu) counts[p.isbn]++;
    std::vector<std::pair<std::string, int>> sorted(counts.begin(), counts.end());
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) {
        return a.second != b.second ? a.second > b.second : a.first < b.first;
    });
    printSectionHeader("TOP 10 SACH DUOC MUON NHIEU NHAT");
    std::cout << Color::BOLD << std::left << std::setw(5) << "Top"
              << std::setw(14) << "ISBN" << std::setw(36) << "Ten sach"
              << std::right << std::setw(10) << "Luot muon" << Color::RESET << "\n";
    std::cout << std::string(65, '-') << "\n";
    for (size_t i = 0; i < sorted.size() && i < 10; ++i) {
        Sach* s = avlSach.search(sorted[i].first);
        std::cout << std::left << std::setw(5) << (i + 1)
                  << std::setw(14) << sorted[i].first
                  << std::setw(36) << truncateText(s ? s->tenSach : "(Da xoa)", 35)
                  << std::right << std::setw(10) << sorted[i].second << "\n";
    }
}

void LibraryManager::thongKeTopDocGia() const {
    auto dsPhieu = dsPhieuMuon.getAll();
    if (dsPhieu.empty()) { printWarning("Chua co phieu muon nao!"); return; }
    std::map<std::string, int> counts;
    for (const auto& p : dsPhieu) counts[p.cmnd]++;
    std::vector<std::pair<std::string, int>> sorted(counts.begin(), counts.end());
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) {
        return a.second != b.second ? a.second > b.second : a.first < b.first;
    });
    printSectionHeader("TOP 10 DOC GIA MUON NHIEU NHAT");
    std::cout << Color::BOLD << std::left << std::setw(5) << "Top"
              << std::setw(14) << "CMND" << std::setw(30) << "Ho ten"
              << std::right << std::setw(10) << "Luot muon" << Color::RESET << "\n";
    std::cout << std::string(59, '-') << "\n";
    for (size_t i = 0; i < sorted.size() && i < 10; ++i) {
        DocGia* d = hashDocGia.search(sorted[i].first);
        std::cout << std::left << std::setw(5) << (i + 1)
                  << std::setw(14) << sorted[i].first
                  << std::setw(30) << truncateText(d ? d->hoTen : "(Da xoa)", 29)
                  << std::right << std::setw(10) << sorted[i].second << "\n";
    }
}

void LibraryManager::thongKeTheoThang() const {
    auto dsPhieu = dsPhieuMuon.getAll();
    if (dsPhieu.empty()) { printWarning("Chua co phieu muon nao!"); return; }
    std::map<std::string, int> counts;
    for (const auto& p : dsPhieu) {
        if (p.ngayMuon.size() >= 7) counts[p.ngayMuon.substr(0, 7)]++;
    }
    printSectionHeader("LUOT MUON THEO THANG");
    for (const auto& kv : counts) {
        std::cout << "  Thang " << kv.first << " : " << kv.second << " luot muon\n";
    }
}

void LibraryManager::thongKeTheoTheLoai() const {
    auto dsPhieu = dsPhieuMuon.getAll();
    if (dsPhieu.empty()) { printWarning("Chua co phieu muon nao!"); return; }
    std::map<std::string, int> counts;
    for (const auto& p : dsPhieu) {
        Sach* s = avlSach.search(p.isbn);
        if (s) counts[s->theLoai]++;
    }
    printSectionHeader("LUOT MUON THEO THE LOAI");
    for (const auto& kv : counts) {
        std::cout << "  " << std::left << std::setw(22) << kv.first << ": " << kv.second << " luot muon\n";
    }
}

void LibraryManager::thongKeTheoDocGia() const {
    auto dsPhieu = dsPhieuMuon.getAll();
    if (dsPhieu.empty()) { printWarning("Chua co phieu muon nao!"); return; }
    std::map<std::string, int> total, active;
    std::map<std::string, long long> fine;
    for (const auto& p : dsPhieu) {
        total[p.cmnd]++;
        if (!p.daTra) active[p.cmnd]++;
        fine[p.cmnd] += p.tienPhat;
    }
    printSectionHeader("THONG KE LUOT MUON THEO DOC GIA");
    std::cout << Color::BOLD << std::left << std::setw(14) << "CMND"
              << std::setw(24) << "Ho ten" << std::right << std::setw(7) << "Tong"
              << std::setw(10) << "Dang muon" << std::setw(15) << "Tong phat" << Color::RESET << "\n";
    std::cout << std::string(70, '-') << "\n";
    for (const auto& kv : total) {
        DocGia* d = hashDocGia.search(kv.first);
        std::cout << std::left << std::setw(14) << kv.first
                  << std::setw(24) << truncateText(d ? d->hoTen : "(Da xoa)", 23)
                  << std::right << std::setw(7) << kv.second
                  << std::setw(10) << active[kv.first]
                  << std::setw(15) << formatCurrencyVND(fine[kv.first]) << "\n";
    }
}

void LibraryManager::goiYSachTheoTheLoai() const {
    std::string isbn = readNonEmptyLine("Nhap ISBN sach goc: ", "ISBN khong duoc de trong!");
    int mode = readIntInRange("Chon thuat toan (1 = BFS, 2 = DFS): ", 1, 2);
    printSectionHeader("GOI Y SACH CUNG THE LOAI (GRAPH)");
    graphSach.printRecommendations(isbn, mode == 2, 10);
}

void LibraryManager::goiYSachTheoLichSu() const {
    std::string cmnd = readNonEmptyLine("Nhap CMND doc gia: ", "CMND khong duoc de trong!");
    DocGia* d = hashDocGia.search(cmnd);
    if (!d) { printError("Doc gia khong ton tai!"); return; }

    std::set<std::string> categories, borrowedISBNs;
    for (const auto& p : dsPhieuMuon.getAll()) {
        if (p.cmnd == cmnd) {
            borrowedISBNs.insert(p.isbn);
            Sach* s = avlSach.search(p.isbn);
            if (s) categories.insert(s->theLoai);
        }
    }
    if (categories.empty()) {
        printWarning("Doc gia chua co lich su muon sach de goi y!");
        return;
    }
    printSectionHeader("GOI Y SACH THEO LICH SU CUA '" + d->hoTen + "'");
    int shown = 0;
    for (const auto& s : avlSach.getAllInOrder()) {
        if (categories.count(s.theLoai) && !borrowedISBNs.count(s.isbn)) {
            std::cout << "  - [" << s.isbn << "] " << s.tenSach << " | " << s.theLoai
                      << " | " << s.tacGia << " (SL: " << s.soLuong << ")\n";
            if (++shown >= 12) break;
        }
    }
    if (shown == 0) printWarning("Khong co sach moi phu hop de goi y!");
}

void LibraryManager::xuatBaoCaoTXT(const std::string& path) const {
    std::ofstream out(path, std::ios::trunc);
    if (!out) { printError("Khong tao duoc file bao cao TXT: " + path); return; }
    auto dsPhieu = dsPhieuMuon.getAll();
    long long tongPhat = 0;
    int dangMuon = 0;
    std::map<std::string, int> byBook, byReader, byMonth, byCat;
    for (const auto& p : dsPhieu) {
        tongPhat += p.tienPhat;
        if (!p.daTra) ++dangMuon;
        byBook[p.isbn]++;
        byReader[p.cmnd]++;
        if (p.ngayMuon.size() >= 7) byMonth[p.ngayMuon.substr(0, 7)]++;
        Sach* s = avlSach.search(p.isbn);
        if (s) byCat[s->theLoai]++;
    }

    out << "======================================================\n";
    out << "           BAO CAO THONG KE THU VIEN                  \n";
    out << "Ngay xuat: " << getCurrentTimestamp() << "\n";
    out << "======================================================\n\n";
    out << "Tong so dau sach : " << avlSach.size() << "\n";
    out << "Tong so doc gia  : " << hashDocGia.size() << "\n";
    out << "Tong phieu muon  : " << dsPhieu.size() << " (Dang muon: " << dangMuon << ")\n";
    out << "Tong tien phat   : " << formatCurrencyVND(tongPhat) << "\n\n";

    std::vector<std::pair<std::string, int>> topBooks(byBook.begin(), byBook.end());
    std::sort(topBooks.begin(), topBooks.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    out << "--- TOP 10 SACH MUON NHIEU NHAT ---\n";
    for (size_t i = 0; i < topBooks.size() && i < 10; ++i) {
        Sach* s = avlSach.search(topBooks[i].first);
        out << (i + 1) << ". " << topBooks[i].first << " | " << (s ? s->tenSach : "Khong ro")
            << " | " << topBooks[i].second << " luot\n";
    }

    std::vector<std::pair<std::string, int>> topReaders(byReader.begin(), byReader.end());
    std::sort(topReaders.begin(), topReaders.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    out << "\n--- TOP 10 DOC GIA MUON NHIEU NHAT ---\n";
    for (size_t i = 0; i < topReaders.size() && i < 10; ++i) {
        DocGia* d = hashDocGia.search(topReaders[i].first);
        out << (i + 1) << ". " << topReaders[i].first << " | " << (d ? d->hoTen : "Khong ro")
            << " | " << topReaders[i].second << " luot\n";
    }

    out << "\n--- LUOT MUON THEO THANG ---\n";
    for (const auto& kv : byMonth) out << "Thang " << kv.first << ": " << kv.second << " luot\n";

    out << "\n--- LUOT MUON THEO THE LOAI ---\n";
    for (const auto& kv : byCat) out << kv.first << ": " << kv.second << " luot\n";

    logger.log("REPORT_TXT", "Xuat bao cao TXT ra " + path);
    printSuccess("Da xuat bao cao TXT ra '" + path + "'!");
}

void LibraryManager::xuatBaoCaoCSV(const std::string& path) const {
    std::ofstream out(path, std::ios::trunc);
    if (!out) { printError("Khong tao duoc file CSV: " + path); return; }
    out << "MaPhieu,CMND,HoTen,ISBN,TenSach,TheLoai,NgayMuon,NgayHenTra,NgayTraThucTe,TrangThai,TienPhat\n";
    for (const auto& p : dsPhieuMuon.getAll()) {
        DocGia* d = hashDocGia.search(p.cmnd);
        Sach* s = avlSach.search(p.isbn);
        out << csvEscape(p.maPhieu) << ","
            << csvEscape(p.cmnd) << ","
            << csvEscape(d ? d->hoTen : "") << ","
            << csvEscape(p.isbn) << ","
            << csvEscape(s ? s->tenSach : "") << ","
            << csvEscape(s ? s->theLoai : "") << ","
            << csvEscape(p.ngayMuon) << ","
            << csvEscape(p.ngayHenTra) << ","
            << csvEscape(p.ngayTraThucTe) << ","
            << (p.daTra ? "Da tra" : "Dang muon") << ","
            << p.tienPhat << "\n";
    }
    logger.log("REPORT_CSV", "Xuat bao cao CSV ra " + path);
    printSuccess("Da xuat bao cao CSV ra '" + path + "'!");
}

void LibraryManager::menuThongKe() {
    int choice = -1;
    do {
        printSectionHeader("THONG KE, BAO CAO & GOI Y");
        std::cout << "1. Top 10 sach duoc muon nhieu nhat\n";
        std::cout << "2. Top 10 doc gia muon nhieu nhat\n";
        std::cout << "3. Luot muon theo thang\n";
        std::cout << "4. Luot muon theo the loai\n";
        std::cout << "5. Luot muon theo tung doc gia\n";
        std::cout << "6. Goi y sach cung the loai \n";
        std::cout << "7. Goi y sach theo lich su muon\n";
        std::cout << "8. Xuat bao cao TXT (data/baocao.txt)\n";
        std::cout << "9. Xuat bao cao CSV (data/baocao.csv)\n";
        std::cout << "0. Quay lai\n";
        choice = readIntInRange("Chon: ", 0, 9);
        switch (choice) {
            case 1: thongKeTopSach(); break;
            case 2: thongKeTopDocGia(); break;
            case 3: thongKeTheoThang(); break;
            case 4: thongKeTheoTheLoai(); break;
            case 5: thongKeTheoDocGia(); break;
            case 6: goiYSachTheoTheLoai(); break;
            case 7: goiYSachTheoLichSu(); break;
            case 8: xuatBaoCaoTXT(dataDir + "/baocao.txt"); break;
            case 9: xuatBaoCaoCSV(dataDir + "/baocao.csv"); break;
            case 0: break;
        }
    } while (choice != 0);
}

// ==================== 5. DEMO CTDL TỰ TÌM HIỂU (TRIE) ====================
void LibraryManager::menuDemoTrie() {
    printSectionHeader("DEMO RIENG CTDL TU TIM HIEU: CAY TRIE (PREFIX TREE)");
    std::cout << "Thong ke Trie hien tai:\n"
              << "  - So dau sach da lap chi muc : " << trieSach.getWordCount() << "\n"
              << "  - Tong so nut trong cay Trie : " << trieSach.getNodeCount() << "\n"
              << "  - Do phuc tap tim tien to    : O(L + K) (L = do dai tien to, K = so ket qua)\n"
              << "  - So sanh voi duyet BST/tuyen tinh: khong can quet toan bo N sach.\n\n";

    std::string prefix = readNonEmptyLine("Nhap tien to ten sach de so sanh Trie vs BST (vd: 'Lap', 'Cau', 'Data'): ",
                                          "Tien to khong duoc de trong!");
    int trieNodes = 0, bstNodes = 0;
    auto rTrie = trieSach.autocomplete(prefix, 20, &trieNodes);
    auto rBST = bstSach.searchByPrefix(prefix, &bstNodes);

    std::cout << "\n--- SO SANH TRUC TIEP ---\n";
    std::cout << "  Trie : tim thay " << rTrie.size() << " sach | So nut da duyet: " << trieNodes << "\n";
    std::cout << "  BST  : tim thay " << rBST.size() << " sach | So nut da duyet: " << bstNodes << "\n\n";
    trieSach.printAutocomplete(prefix, 20);
}

// ==================== 6. LƯU TRỮ NHỊ PHÂN (.dat) & SAO LƯU ====================
bool LibraryManager::saveData() {
    bool ok = true;

    // 1. Lưu sách (data/sach.dat)
    {
        std::ofstream out(fileSach, std::ios::binary | std::ios::trunc);
        if (!out) ok = false;
        else {
            const char magic[4] = {'S', 'A', 'C', '1'};
            out.write(magic, 4);
            auto books = avlSach.getAllInOrder();
            uint32_t cnt = static_cast<uint32_t>(books.size());
            out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
            for (const auto& s : books) {
                writeStringBin(out, s.isbn);
                writeStringBin(out, s.tenSach);
                writeStringBin(out, s.theLoai);
                writeStringBin(out, s.tacGia);
                out.write(reinterpret_cast<const char*>(&s.namXuatBan), sizeof(s.namXuatBan));
                out.write(reinterpret_cast<const char*>(&s.soLuong), sizeof(s.soLuong));
            }
            if (!out) ok = false;
        }
    }

    // 2. Lưu độc giả (data/docgia.dat)
    {
        std::ofstream out(fileDocGia, std::ios::binary | std::ios::trunc);
        if (!out) ok = false;
        else {
            const char magic[4] = {'D', 'G', 'I', '1'};
            out.write(magic, 4);
            auto readers = hashDocGia.getAll();
            uint32_t cnt = static_cast<uint32_t>(readers.size());
            out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
            for (const auto& d : readers) {
                writeStringBin(out, d.cmnd);
                writeStringBin(out, d.hoTen);
                writeStringBin(out, d.email);
                writeStringBin(out, d.sdt);
                writeStringBin(out, d.loaiThe);
            }
            if (!out) ok = false;
        }
    }

    // 3. Lưu phiếu mượn (data/phieumuon.dat)
    {
        std::ofstream out(filePhieuMuon, std::ios::binary | std::ios::trunc);
        if (!out) ok = false;
        else {
            const char magic[4] = {'P', 'M', 'U', '1'};
            out.write(magic, 4);
            auto loans = dsPhieuMuon.getAll();
            uint32_t cnt = static_cast<uint32_t>(loans.size());
            out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
            for (const auto& p : loans) {
                writeStringBin(out, p.maPhieu);
                writeStringBin(out, p.cmnd);
                writeStringBin(out, p.isbn);
                writeStringBin(out, p.ngayMuon);
                writeStringBin(out, p.ngayHenTra);
                writeStringBin(out, p.ngayTraThucTe);
                uint8_t dt = p.daTra ? 1 : 0;
                out.write(reinterpret_cast<const char*>(&dt), sizeof(dt));
                out.write(reinterpret_cast<const char*>(&p.tienPhat), sizeof(p.tienPhat));
            }
            if (!out) ok = false;
        }
    }

    // 4. Lưu lịch sử giao dịch (data/lichsu.dat)
    if (!lichSuGiaoDich.saveBinary(fileLichSu)) ok = false;

    if (ok) {
        logger.log("SAVE", "Da luu toan bo du lieu nhi phan (.dat)");
        printSuccess("Da luu du lieu nhi phan (.dat) thanh cong!");
    } else {
        printError("Co loi khi luu mot so file nhi phan!");
    }
    return ok;
}

bool LibraryManager::loadData() {
    avlSach.clear();
    hashDocGia.clear();
    dsPhieuMuon.clear();
    lichSuGiaoDich.clear();
    bool loadedAny = false;

    // 1. Đọc sách
    {
        std::ifstream in(fileSach, std::ios::binary);
        char magic[4] = {};
        if (in && in.read(magic, 4) && std::memcmp(magic, "SAC1", 4) == 0) {
            uint32_t cnt = 0;
            if (in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt))) {
                for (uint32_t i = 0; i < cnt; ++i) {
                    Sach s;
                    if (!readStringBin(in, s.isbn) || !readStringBin(in, s.tenSach) ||
                        !readStringBin(in, s.theLoai) || !readStringBin(in, s.tacGia) ||
                        !in.read(reinterpret_cast<char*>(&s.namXuatBan), sizeof(s.namXuatBan)) ||
                        !in.read(reinterpret_cast<char*>(&s.soLuong), sizeof(s.soLuong))) {
                        break;
                    }
                    avlSach.insert(s);
                }
                loadedAny = true;
            }
        }
    }

    // 2. Đọc độc giả
    {
        std::ifstream in(fileDocGia, std::ios::binary);
        char magic[4] = {};
        if (in && in.read(magic, 4) && std::memcmp(magic, "DGI1", 4) == 0) {
            uint32_t cnt = 0;
            if (in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt))) {
                for (uint32_t i = 0; i < cnt; ++i) {
                    DocGia d;
                    if (!readStringBin(in, d.cmnd) || !readStringBin(in, d.hoTen) ||
                        !readStringBin(in, d.email) || !readStringBin(in, d.sdt) ||
                        !readStringBin(in, d.loaiThe)) {
                        break;
                    }
                    hashDocGia.insertOrUpdate(d);
                }
                loadedAny = true;
            }
        }
    }

    // 3. Đọc phiếu mượn
    {
        std::ifstream in(filePhieuMuon, std::ios::binary);
        char magic[4] = {};
        if (in && in.read(magic, 4) && std::memcmp(magic, "PMU1", 4) == 0) {
            uint32_t cnt = 0;
            if (in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt))) {
                for (uint32_t i = 0; i < cnt; ++i) {
                    PhieuMuon p;
                    uint8_t dt = 0;
                    if (!readStringBin(in, p.maPhieu) || !readStringBin(in, p.cmnd) ||
                        !readStringBin(in, p.isbn) || !readStringBin(in, p.ngayMuon) ||
                        !readStringBin(in, p.ngayHenTra) || !readStringBin(in, p.ngayTraThucTe) ||
                        !in.read(reinterpret_cast<char*>(&dt), sizeof(dt)) ||
                        !in.read(reinterpret_cast<char*>(&p.tienPhat), sizeof(p.tienPhat))) {
                        break;
                    }
                    p.daTra = (dt != 0);
                    dsPhieuMuon.append(p);
                }
                loadedAny = true;
            }
        }
    }

    // 4. Đọc lịch sử giao dịch
    if (lichSuGiaoDich.loadBinary(fileLichSu)) {
        loadedAny = true;
    }

    syncBookIndexes();
    if (loadedAny) {
        printSuccess("Da tai du lieu tu file nhi phan (.dat): "
                     + std::to_string(avlSach.size()) + " sach, "
                     + std::to_string(hashDocGia.size()) + " doc gia, "
                     + std::to_string(dsPhieuMuon.size()) + " phieu muon.");
        logger.log("LOAD", "Tai du lieu thanh cong");
    } else {
        printWarning("Chua tim thay file .dat hop le, khoi tao du lieu trong.");
    }
    return loadedAny;
}

bool LibraryManager::backupData() const {
    std::string stamp = getCurrentDateStamp();
    std::string backupDir = dataDir + "/backups";
    bool ok1 = copyBinaryFile(fileSach, backupDir + "/sach_" + stamp + ".dat");
    bool ok2 = copyBinaryFile(fileDocGia, backupDir + "/docgia_" + stamp + ".dat");
    bool ok3 = copyBinaryFile(filePhieuMuon, backupDir + "/phieumuon_" + stamp + ".dat");
    bool ok4 = copyBinaryFile(fileLichSu, backupDir + "/lichsu_" + stamp + ".dat");

    if (ok1 && ok2 && ok3 && ok4) {
        logger.log("BACKUP", "Sao luu thanh cong ngay " + stamp);
        printSuccess("Da sao luu toan bo 4 file .dat vao '" + backupDir + "' (ngay " + stamp + ")!");
        return true;
    }
    printWarning("Sao luu chua day du (kiem tra thu muc '" + backupDir + "' va file nguon).");
    return false;
}
