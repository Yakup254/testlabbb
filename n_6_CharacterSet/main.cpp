#include <iostream>
#include "CharacterSet.h"

int main()
{
    std::cout << "Enter string for Set A: ";
    CharacterSet setA;
    std::cin >> setA;

    CharacterSet setB("characters");

    std::cout << "Set A: " << setA << " | Cardinality: " << setA.getCardinality() << std::endl;
    std::cout << "Set B: " << setB << " | Cardinality: " << setB.getCardinality() << std::endl;


    return 0;
}
