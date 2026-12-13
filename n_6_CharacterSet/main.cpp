#include <iostream>
#include <string>
#include "CharacterSet.h"

namespace
{
    void printSet(const char* label, const CharacterSet& set)
    {
        std::cout << label << ": " << set
                  << " | Cardinality: " << set.getCardinality()
                  << std::endl;
    }
}

int main()
{
    std::cout << "===== CharacterSet Demo =====" << std::endl << std::endl;

    // --- 1) Construction from console ---
    std::cout << "Enter string for Set A: ";
    CharacterSet setA;
    std::cin >> setA;

    // --- 2) Construction from a string literal ---
    CharacterSet setB("characters");

    std::cout << std::endl;
    printSet("Set A", setA);
    printSet("Set B", setB);

    // --- 3) Membership and cardinality ---
    std::cout << std::endl << "--- Membership ---" << std::endl;
    std::cout << "A contains 'a': " << (setA.contains('a') ? "yes" : "no") << std::endl;
    std::cout << "A contains 'z': " << (setA.contains('z') ? "yes" : "no") << std::endl;

    // --- 4) Union, intersection, difference ---
    std::cout << std::endl << "--- Set operations ---" << std::endl;
    CharacterSet setUnion = setA | setB;
    CharacterSet setIntersection = setA & setB;
    CharacterSet setDifference = setA / setB;

    printSet("A | B (union)", setUnion);
    printSet("A & B (intersection)", setIntersection);
    printSet("A / B (difference)", setDifference);

    // --- 5) Complement ---
    std::cout << std::endl << "--- Complement ---" << std::endl;
    CharacterSet setComplement = ~setA;
    std::cout << "~A cardinality: " << setComplement.getCardinality()
              << " (all 256 chars minus A)" << std::endl;

    // --- 6) Add / remove a single symbol ---
    std::cout << std::endl << "--- Add / remove symbol ---" << std::endl;
    CharacterSet setPlus = setA + 'z';
    CharacterSet setMinus = setA - 'a';
    printSet("A + 'z'", setPlus);
    printSet("A - 'a'", setMinus);

    // --- 7) Equality ---
    std::cout << std::endl << "--- Equality ---" << std::endl;
    std::cout << "A == B: " << (setA == setB ? "yes" : "no") << std::endl;
    CharacterSet setCopy = setA;
    std::cout << "A == copy of A: " << (setA == setCopy ? "yes" : "no") << std::endl;

    std::cout << std::endl << "===== Demo finished =====" << std::endl;
    return 0;
}
