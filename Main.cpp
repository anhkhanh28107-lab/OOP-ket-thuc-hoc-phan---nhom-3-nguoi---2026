#include "Editor.h"
#include "Exceptions.h"

#include <iostream>
#include <string>

int main() {
    Editor editor("Xin chao OOP C++");
    int choice = -1;

    while (choice != 0) {
        std::cout << "\nNoi dung: \"" << editor.content() << "\" (Undo: "
                  << editor.undoCount() << ")\n"
                  << "1. Chen  2. Xoa  3. Copy  4. Paste  5. Undo  0. Thoat\n"
                  << "Chon: ";
        if (!(std::cin >> choice)) {
            break;
        }

        try {
            if (choice == 1) {
                std::size_t pos;
                std::string text;
                std::cout << "Vi tri chen: ";
                std::cin >> pos;
                std::cout << "Noi dung chen: ";
                std::cin >> text;
                editor.insertText(pos, text);
            } else if (choice == 2) {
                std::size_t pos, len;
                std::cout << "Vi tri va so ky tu can xoa: ";
                std::cin >> pos >> len;
                editor.deleteText(TextSpan(pos, len));
            } else if (choice == 3) {
                std::size_t pos, len;
                std::cout << "Vi tri va do dai can copy: ";
                std::cin >> pos >> len;
                editor.copy(TextSpan(pos, len));
            } else if (choice == 4) {
                std::size_t pos;
                std::cout << "Vi tri dan: ";
                std::cin >> pos;
                editor.paste(pos);
            } else if (choice == 5) {
                editor.undo();
            }
        } catch (const InvalidPosition& ex) {
            std::cout << "[Loi vi tri] " << ex.what() << "\n";
        } catch (const NothingToUndo& ex) {
            std::cout << "[Loi Undo] " << ex.what() << "\n";
        }
    }
    return 0;
}
