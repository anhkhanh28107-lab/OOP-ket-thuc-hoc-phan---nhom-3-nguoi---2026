#include "Editor.h"
#include "Exceptions.h"

#include <cstddef>
#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

// Sua loi treo vo han khi stdin dong (Ctrl+Z + Enter tren Windows hoac het pipe)
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    if (!std::getline(std::cin, value)) {
        throw std::runtime_error("Het du lieu nhap (EOF).");
    }
    return value;
}

int readChoice(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::string line = readLine(prompt);
        std::istringstream iss(line);
        int value = 0;
        char extra = '\0';
        if ((iss >> value) && !(iss >> extra) && value >= minVal && value <= maxVal) {
            return value;
        }
        std::cout << "Lua chon khong hop le. Nhap so tu "
                  << minVal << " den " << maxVal << ".\n";
    }
}

std::size_t readSize(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        std::istringstream iss(line);
        long long value = -1;
        char extra = '\0';
        if ((iss >> value) && !(iss >> extra) && value >= 0) {
            return static_cast<std::size_t>(value);
        }
        std::cout << "Gia tri khong hop le. Nhap so nguyen >= 0.\n";
    }
}

void printState(const Editor& editor) {
    std::cout << "\n----------------------------------------\n";
    std::cout << "Noi dung (dai " << editor.length() << "): \"" << editor.content() << "\"\n";
    std::cout << "Undo: " << editor.history().undoCount()
              << " | Redo: " << editor.history().redoCount() << "\n";
    std::cout << "----------------------------------------\n";
}

void printMenu() {
    std::cout << "\n=== MO PHONG TRINH SOAN THAO VAN BAN ===\n"
              << "1. Chen van ban (Insert)\n"
              << "2. Xoa van ban (Delete)\n"
              << "3. Thay the van ban (Replace)\n"
              << "4. Dinh dang chu HOA / thuong (Format)\n"
              << "5. Sao chep (Copy)\n"
              << "6. Dan (Paste)\n"
              << "7. Hoan tac (Undo)\n"
              << "8. Lam lai (Redo)\n"
              << "9. Tim kiem & Thong ke tu (STL)\n"
              << "10. Xem lich su lenh & Clipboard\n"
              << "11. Luu file (Save)\n"
              << "12. Mo file (Load)\n"
              << "13. Chay kich ban Demo tu dong\n"
              << "0. Thoat\n";
}

void runAutoDemo() {
    std::cout << "\n>>> BAT DAU DEMO TU DONG <<<\n";
    Editor demo("Hello C++ world");
    printState(demo);

    demo.insertText(15, " OOP!");
    std::cout << "[1] Insert \" OOP!\" vao cuoi:\n";
    printState(demo);

    demo.formatText(TextSpan{6, 3}, FormatType::Lowercase);
    std::cout << "[2] Format chu thuong doan [6, 3]:\n";
    printState(demo);

    demo.replaceText(TextSpan{10, 5}, "2026");
    std::cout << "[3] Replace \"world\" -> \"2026\":\n";
    printState(demo);

    demo.copy(TextSpan{0, 5});
    demo.paste(demo.length());
    std::cout << "[4] Copy \"Hello\" va Paste vao cuoi:\n";
    printState(demo);

    demo.undo();
    demo.undo();
    std::cout << "[5] Undo 2 lan:\n";
    printState(demo);

    demo.redo();
    std::cout << "[6] Redo 1 lan:\n";
    printState(demo);

    // Chung minh an toan ngoai le (Strong Exception Safety)
    std::cout << "[7] Thu xoa sai vi tri (999, 5) de kiem tra ngoai le:\n";
    try {
        demo.deleteText(TextSpan{999, 5});
    } catch (const InvalidPosition& ex) {
        std::cout << "    Bat duoc InvalidPosition: " << ex.what() << "\n";
    }
    std::cout << "    Trang thai van ban sau loi (van nguyen ven): \"" << demo.content() << "\"\n";

    // Kiem tra ngoai le NothingToUndo
    Editor emptyEditor;
    try {
        emptyEditor.undo();
    } catch (const NothingToUndo& ex) {
        std::cout << "[8] Bat duoc NothingToUndo: " << ex.what() << "\n";
    }

    // Kiem tra Save / Load file
    const std::string demoFile = "demo_output.txt";
    demo.saveToFile(demoFile);
    Editor loadedEditor;
    loadedEditor.loadFromFile(demoFile);
    std::cout << "[9] Save & Load tu \"" << demoFile << "\": \"" << loadedEditor.content() << "\"\n";
    std::cout << ">>> KET THUC DEMO TU DONG <<<\n";
}

} // namespace

int main() {
    try {
        Editor editor("Xin chao OOP C++");
        bool running = true;

        while (running) {
            printState(editor);
            printMenu();
            int choice = readChoice("Chon chuc nang (0-13): ", 0, 13);

            try {
                switch (choice) {
                case 1: {
                    std::size_t pos = readSize("Nhap vi tri chen: ");
                    std::string text = readLine("Nhap noi dung chen: ");
                    editor.insertText(pos, text);
                    break;
                }
                case 2: {
                    std::size_t pos = readSize("Nhap vi tri bat dau xoa: ");
                    std::size_t len = readSize("Nhap so ky tu can xoa: ");
                    editor.deleteText(TextSpan{pos, len});
                    break;
                }
                case 3: {
                    std::size_t pos = readSize("Nhap vi tri bat dau thay the: ");
                    std::size_t len = readSize("Nhap do dai doan cu: ");
                    std::string newText = readLine("Nhap chuoi moi: ");
                    editor.replaceText(TextSpan{pos, len}, newText);
                    break;
                }
                case 4: {
                    std::size_t pos = readSize("Nhap vi tri bat dau: ");
                    std::size_t len = readSize("Nhap do dai: ");
                    int mode = readChoice("Chon kieu (1: IN HOA, 2: chu thuong): ", 1, 2);
                    FormatType type = (mode == 1) ? FormatType::Uppercase : FormatType::Lowercase;
                    editor.formatText(TextSpan{pos, len}, type);
                    break;
                }
                case 5: {
                    std::size_t pos = readSize("Nhap vi tri bat dau copy: ");
                    std::size_t len = readSize("Nhap do dai copy: ");
                    editor.copy(TextSpan{pos, len});
                    std::cout << "Da sao chep vao Clipboard.\n";
                    break;
                }
                case 6: {
                    std::size_t pos = readSize("Nhap vi tri dan (paste): ");
                    editor.paste(pos);
                    break;
                }
                case 7:
                    editor.undo();
                    std::cout << "Da Undo thanh cong.\n";
                    break;
                case 8:
                    editor.redo();
                    std::cout << "Da Redo thanh cong.\n";
                    break;
                case 9: {
                    std::string keyword = readLine("Nhap tu khoa can tim: ");
                    auto positions = editor.search(keyword);
                    std::cout << "Tim thay " << positions.size() << " vi tri:";
                    for (std::size_t p : positions) {
                        std::cout << ' ' << p;
                    }
                    std::cout << "\nTan suat cac tu:\n";
                    for (const auto& [word, count] : editor.wordFrequency()) {
                        std::cout << "  - " << word << ": " << count << "\n";
                    }
                    std::size_t minLen = readSize("Dem so tu dai hon bao nhieu ky tu? ");
                    std::cout << "So tu dai hon " << minLen << " ky tu: "
                              << editor.countWordsLongerThan(minLen) << "\n";
                    break;
                }
                case 10: {
                    std::cout << "\nLich su Undo:\n";
                    auto items = editor.history().listUndoHistory();
                    if (items.empty()) {
                        std::cout << "  (rong)\n";
                    } else {
                        for (std::size_t i = 0; i < items.size(); ++i) {
                            std::cout << "  " << (i + 1) << ". " << items[i] << "\n";
                        }
                    }
                    std::cout << "Clipboard gan day:\n";
                    if (editor.clipboard().empty()) {
                        std::cout << "  (rong)\n";
                    } else {
                        for (const auto& clip : editor.clipboard().history()) {
                            std::cout << "  - \"" << clip << "\"\n";
                        }
                    }
                    break;
                }
                case 11: {
                    std::string path = readLine("Nhap ten file de luu (vd: data.txt): ");
                    editor.saveToFile(path);
                    std::cout << "Da luu thanh cong vao " << path << "\n";
                    break;
                }
                case 12: {
                    std::string path = readLine("Nhap ten file de mo (vd: data.txt): ");
                    editor.loadFromFile(path);
                    std::cout << "Da tai thanh cong tu " << path << "\n";
                    break;
                }
                case 13:
                    runAutoDemo();
                    break;
                case 0:
                    running = false;
                    break;
                }
            } catch (const InvalidPosition& ex) {
                std::cout << "[Loi vi tri] " << ex.what() << "\n";
            } catch (const NothingToUndo& ex) {
                std::cout << "[Loi Undo] " << ex.what() << "\n";
            } catch (const NothingToRedo& ex) {
                std::cout << "[Loi Redo] " << ex.what() << "\n";
            } catch (const FileIOException& ex) {
                std::cout << "[Loi File] " << ex.what() << "\n";
            }
        }
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "\n[Thoat chuong trinh] " << ex.what() << "\n";
        return 1;
    }
}
