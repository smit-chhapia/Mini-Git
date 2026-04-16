#ifdef _WIN32
#include "../include/repo.h"
#include <iostream>
#include <string>
#include <sstream>

#include <windows.h>
#endif

void printBanner() {
    std::cout << "\n";
    std::cout << "  \033[36m███╗   ███╗██╗███╗   ██╗██╗       ██████╗ ██╗████████╗\033[0m\n";
    std::cout << "  \033[36m████╗ ████║██║████╗  ██║██║      ██╔════╝ ██║╚══██╔══╝\033[0m\n";
    std::cout << "  \033[36m██╔████╔██║██║██╔██╗ ██║██║█████╗██║  ███╗██║   ██║   \033[0m\n";
    std::cout << "  \033[36m██║╚██╔╝██║██║██║╚██╗██║██║╚════╝██║   ██║██║   ██║   \033[0m\n";
    std::cout << "  \033[36m██║ ╚═╝ ██║██║██║ ╚████║██║      ╚██████╔╝██║   ██║   \033[0m\n";
    std::cout << "  \033[36m╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝       ╚═════╝ ╚═╝   ╚═╝   \033[0m\n";
    std::cout << "  \033[90mA simplified Git — blob-based version control\033[0m\n\n";
}

void printHelp() {
    std::cout << "\n\033[1mCommands:\033[0m\n";
    std::cout << "  \033[32minit\033[0m                  Initialize a new repository\n";
    std::cout << "  \033[32madd\033[0m <file>            Stage a file for commit\n";
    std::cout << "  \033[32mcommit\033[0m <message>      Commit staged files with a message\n";
    std::cout << "  \033[32mlog\033[0m                   Show commit history\n";
    std::cout << "  \033[32mstatus\033[0m                Show staged files\n";
    std::cout << "  \033[32mcheckout\033[0m <hash>       Restore files from a past commit\n";
    std::cout << "  \033[32mhelp\033[0m                  Show this help message\n";
    std::cout << "  \033[32mexit\033[0m                  Quit Mini-Git\n\n";
}

int main() {
    Repo repo;
    std::string input;

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    printBanner();
    printHelp();

    while (true) {
        std::cout << "\033[1;35mMini-Git >\033[0m ";
        std::getline(std::cin, input);

        if (input.empty()) continue;

        // Parse command and arguments
        std::istringstream iss(input);
        std::string command;
        iss >> command;

        if (command == "exit" || command == "quit") {
            std::cout << "Goodbye!\n";
            break;

        } else if (command == "init") {
            repo.init();

        } else if (command == "add") {
            std::string filename;
            iss >> filename;
            if (filename.empty()) {
                std::cout << "Usage: add <filename>\n";
            } else {
                repo.add(filename);
            }

        } else if (command == "commit") {
            // Get the rest of the line as the commit message
            std::string message;
            std::getline(iss, message);

            // Trim leading space
            if (!message.empty() && message[0] == ' ')
                message = message.substr(1);

            // Strip surrounding quotes if present
            if (message.size() >= 2 && message.front() == '"' && message.back() == '"')
                message = message.substr(1, message.size() - 2);

            if (message.empty()) {
                std::cout << "Usage: commit <message>\n";
            } else {
                repo.commit(message);
            }

        } else if (command == "log") {
            repo.log();

        } else if (command == "status") {
            repo.status();

        } else if (command == "checkout") {
            std::string hash;
            iss >> hash;
            if (hash.empty()) {
                std::cout << "Usage: checkout <commit-hash>\n";
            } else {
                repo.checkout(hash);
            }

        } else if (command == "help") {
            printHelp();

        } else {
            std::cout << "Unknown command: '" << command
                      << "'. Type 'help' for available commands.\n";
        }
    }

    return 0;
}
