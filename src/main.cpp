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
    std::cout << " in " << hashTime.count() << " microseconds" << std::endl;

    std::cout << "Red-Black tree " << searchName << ": ";
    if (treeMatch)
        std::cout << "found user ID " << treeMatch->userID;
    else
        std::cout << "not found";
    std::cout << " in " << treeTime.count() << " microseconds" << std::endl;
}

template <typename HashSearch, typename TreeSearch>
void executeMany(const std::string& searchName, HashSearch hashSearch, TreeSearch treeSearch) {
    const auto hashStart = std::chrono::steady_clock::now();
    const auto hashMatches = hashSearch();
    const auto hashEnd = std::chrono::steady_clock::now();

    const auto treeStart = std::chrono::steady_clock::now();
    const auto treeMatches = treeSearch();
    const auto treeEnd = std::chrono::steady_clock::now();

    const auto hashTime = std::chrono::duration_cast<std::chrono::microseconds>(hashEnd - hashStart);
    const auto treeTime = std::chrono::duration_cast<std::chrono::microseconds>(treeEnd - treeStart);

    std::cout << "HashMap " << searchName << ": " << hashMatches.size()
              << " matches in " << hashTime.count() << " microseconds" << std::endl;
    std::cout << "Red-Black tree " << searchName << ": " << treeMatches.size()
              << " matches in " << treeTime.count() << " microseconds" << std::endl;
}

void printNames(std::vector<std::string> names) {

    std::cout << "List of all possible display names" << std::endl;
    for (int i = 0; i < names.size(); ++i) {
        std::cout << names[i] << std::endl;
    }
}
int main() {

    std::vector<std::string> statuses = {"online", "offline"}; // Possible statuses
    std::vector<std::string> names; // Unique names

    
    HashMap m = HashMap(10000); // Unordered map
    RedBlackTree s = RedBlackTree(); // Ordered map


    // Stores randomly-generated values
    std::vector<std::string> emails, displayNames, st;


    for (int i = 0; i < 20; ++i) {
        names.push_back(std::string(faker::person::firstName())); // add display names

    }
 
    for (int i = 0; i < 100000; ++i) {
        emails.push_back(std::string(faker::internet::email())); //Add emails
        displayNames.push_back(std::string(faker::helper::randomElement(names))); // add display names
        st.push_back(std::string(faker::helper::randomElement(statuses))); // add statuses
        
        

    }

    const auto insertStart = std::chrono::steady_clock::now();

    // Inserts 100000 users in hash map
    for (int i = 0; i < 100000; ++i) {
        m.insert(i, emails[i], displayNames[i], st[i]);        
    }
    const auto insertEnd = std::chrono::steady_clock::now();
    const auto insertTime = std::chrono::duration_cast<std::chrono::milliseconds>(insertEnd - insertStart);
    std::cout << "HashMap insert (100000 users): " << insertTime.count() << " ms" << std::endl;

    const auto rbInsertStart = std::chrono::steady_clock::now();

    // Inserts 100000 users in ordered map
    for (int i = 0; i < 100000; ++i) {
        s.insert(i, emails[i], displayNames[i], st[i]); 

    }
    const auto rbInsertEnd = std::chrono::steady_clock::now();
    const auto rbInsertTime = std::chrono::duration_cast<std::chrono::milliseconds>(rbInsertEnd - rbInsertStart);
    std::cout << "Red-Black tree insert (100000 users): " << rbInsertTime.count() << " ms" << std::endl;




    while (true) {

        std::cout << "Selection an option:" << std::endl;
        std::cout << "1: Search by id" << std::endl;
        std::cout << "2: Search by a random email" << std::endl;
        std::cout << "3: Search by display name" << std::endl;
        std::cout << "4: Search by status" << std::endl;
        std::cout << "5: Exit" << std::endl;

        int option;
        std::cin >> option;

        if (option == 1) {
            int userID;
            std::cout << "Enter ID from 0 to 99999: ";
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
                      << " in " << hashTime.count() << " microseconds" << std::endl;
            std::cout << "Red-Black tree ID search: " << (treeFound ? "found" : "not found")
                      << " in " << treeTime.count() << " microseconds" << std::endl;
        } else if (option == 2) {
            const std::string email = faker::helper::randomElement(emails);
            std::cout << "Searching for random email: " << email << std::endl;
            execute("email search",
                    [&]() { return m.findByEmail(email); },
                    [&]() { return s.findByEmail(email); });
        } else if (option == 3) {
            printNames(names);
            std::string displayName;
            std::cout << "Enter display name: ";
            std::cin >> displayName;

executeMany("display name search",
        [&]() { return m.findByDisplayName(displayName); },
        [&]() { return s.findByDisplayName(displayName); });
        } else if (option == 4) {
            std::string status;
            std::cout << "Statuses:" << std::endl;;
            std::cout << "online" << std::endl;
            std::cout << "offline" << std::endl;
            std::cout << "Enter status: ";
            std::cin >> status;

executeMany("status search",
        [&]() { return m.findByStatus(status); },
        [&]() { return s.findByStatus(status); });
        }
        
        else if (option == 5) {
            break;
        }
    }
    m.removeAll();
    s.removeAll();
    return 0;
}