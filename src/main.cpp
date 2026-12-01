#include <iostream>
#include <chrono>
#include "faker-cxx/faker.h"
#include <vector>
#include <string>
#include "HashMap.h"
#include "RedBlack.h"

template <typename HashSearch, typename TreeSearch>
// Tracks time to execute options 1-6
void execute(const std::string& searchName, HashSearch hashSearch, TreeSearch treeSearch) {
    const auto hashStart = std::chrono::steady_clock::now();
    const auto hashMatch = hashSearch();
    const auto hashEnd = std::chrono::steady_clock::now();

    const auto treeStart = std::chrono::steady_clock::now();
    const auto treeMatch = treeSearch();
    const auto treeEnd = std::chrono::steady_clock::now();

    const auto hashTime = std::chrono::duration_cast<std::chrono::microseconds>(hashEnd - hashStart);
    const auto treeTime = std::chrono::duration_cast<std::chrono::microseconds>(treeEnd - treeStart);

    std::cout << "HashMap " << searchName << ": ";
    if (hashMatch)
        std::cout << "found user ID " << hashMatch->userID;
    else
        std::cout << "not found";
    std::cout << " in " << hashTime.count() << " us" << std::endl;

    std::cout << "Red-Black tree " << searchName << ": ";
    if (treeMatch)
        std::cout << "found user ID " << treeMatch->userID;
    else
        std::cout << "not found";
    std::cout << " in " << treeTime.count() << " us" << std::endl;
}

int main() {

    std::vector<std::string> statuses = {"active", "offline"};

    
    HashMap m = HashMap(10000); // Unordered map
    RedBlackTree s = RedBlackTree(); // Ordered map


    // Stores randomly-generated values
    std::vector<std::string> emails, usernames, displayNames, st;


    for (int i = 0; i < 100000; ++i) {
        emails.push_back(std::string(faker::internet::email())); //Add emails
        usernames.push_back(std::string(faker::internet::username())); // Add usernames
        displayNames.push_back(std::string(faker::person::firstName())); // add display names
        st.push_back(std::string(faker::helper::randomElement(statuses))); // add statuses
        
        

    }

    const auto insertStart = std::chrono::steady_clock::now();

    // Inserts 100000 users in hash map
    for (int i = 0; i < 100000; ++i) {
        m.insert(i, emails[i], usernames[i], displayNames[i], st[i]);        
    }
    const auto insertEnd = std::chrono::steady_clock::now();
    const auto insertTime = std::chrono::duration_cast<std::chrono::milliseconds>(insertEnd - insertStart);
    std::cout << "HashMap insert (100000 users): " << insertTime.count() << " ms" << std::endl;

    const auto rbInsertStart = std::chrono::steady_clock::now();

    // Inserts 100000 users in ordered map
    for (int i = 0; i < 100000; ++i) {
        s.insert(i, emails[i], usernames[i], displayNames[i], st[i]); 

    }
    const auto rbInsertEnd = std::chrono::steady_clock::now();
    const auto rbInsertTime = std::chrono::duration_cast<std::chrono::milliseconds>(rbInsertEnd - rbInsertStart);
    std::cout << "Red-Black tree insert (100000 users): " << rbInsertTime.count() << " ms" << std::endl;




    while (true) {

        std::cout << "Selection an option:" << std::endl;
        std::cout << "1: Search by id" << std::endl;
        std::cout << "2: Search by email" << std::endl;
        std::cout << "3: Search by username" << std::endl;
        std::cout << "4: Search by display name" << std::endl;
        std::cout << "5: Search by status" << std::endl;
        std::cout << "6: Exit" << std::endl;

        int option;
        std::cin >> option;

        if (option == 1) {
            int userID;
            std::cout << "Enter ID: ";
            std::cin >> userID;

            const auto hashStart = std::chrono::steady_clock::now();
            const bool hashFound = m.find(userID);
            const auto hashEnd = std::chrono::steady_clock::now();

            const auto treeStart = std::chrono::steady_clock::now();
            const bool treeFound = s.search(userID) != nullptr;
            const auto treeEnd = std::chrono::steady_clock::now();

            const auto hashTime = std::chrono::duration_cast<std::chrono::microseconds>(hashEnd - hashStart);
            const auto treeTime = std::chrono::duration_cast<std::chrono::microseconds>(treeEnd - treeStart);

            std::cout << "HashMap ID search: " << (hashFound ? "found" : "not found")
                      << " in " << hashTime.count() << " us" << std::endl;
            std::cout << "Red-Black tree ID search: " << (treeFound ? "found" : "not found")
                      << " in " << treeTime.count() << " us" << std::endl;
        } else if (option == 2) {
            std::string email;
            std::cout << "Enter email: ";
            std::cin >> email;
execute("email search",
        [&]() { return m.findByEmail(email); },
        [&]() { return s.findByEmail(email); });
        } else if (option == 3) {
            std::string username;
            std::cout << "Enter username: ";
            std::cin >> username;

execute("email search",
        [&]() { return m.findByEmail(username); },
        [&]() { return s.findByEmail(username); });



        } else if (option == 4) {
            std::string displayName;
            std::cout << "Enter display name: ";
            std::cin >> displayName;

execute("email search",
        [&]() { return m.findByEmail(displayName); },
        [&]() { return s.findByEmail(displayName); });
        } else if (option == 5) {
            std::string status;
            std::cout << "Enter status: ";
            std::cin >> status;

execute("email search",
        [&]() { return m.findByEmail(status); },
        [&]() { return s.findByEmail(status); });
        }
        
        else if (option == 6) {
            break;
        }
    }
    m.removeAll();
    s.removeAll();
    return 0;
}