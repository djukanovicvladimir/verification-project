//
// Created by Carolina P. Nogueira 2016
//

#include <iostream>
#include <string>
#include "Manager.h"

using namespace ClassProject;

int main(int argc, char* argv[])
{    
    std::cout << "Building ROBDD for: f = (a + b) * c * d\n" << std::endl;

    Manager manager;
    
    // Create variables a, b, c, d
    BDD_ID a = manager.createVar("a");
    BDD_ID b = manager.createVar("b");
    BDD_ID c = manager.createVar("c");
    BDD_ID d = manager.createVar("d");

    std::cout << "Adding variables a, b, c, d\n" << std::endl;

    BDD_ID ab = manager.or2(a, b);          // a + b
    BDD_ID cd = manager.and2(c, d);         // c * d
    BDD_ID f = manager.and2(ab, cd);         // (a + b) * c * d  

    manager.printUniqueTable();
    std::cout << "Table size: " << manager.uniqueTableSize() << std::endl;

    std::cout << "\nROBDD built successfully!" << std::endl;
    manager.visualizeBDD("robdd_visualization.dot", f);
    std::cout << "ROBDD visualization saved to build/robdd_visualization.dot" << std::endl;

    return 0;
}
