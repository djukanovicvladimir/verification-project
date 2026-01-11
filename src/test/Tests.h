//
// Created by tobias on 21.11.16.
//

#ifndef VDSPROJECT_TESTS_H
#define VDSPROJECT_TESTS_H

#include <gtest/gtest.h>
#include "../Manager.h"

struct test_node{
    ClassProject::BDD_ID id;

    std::set<ClassProject::BDD_ID> reachable_nodes;
    std::set<ClassProject::BDD_ID> reachable_vars;

    bool isVar;
    bool isConstant;

};

#endif
