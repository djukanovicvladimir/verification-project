#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "Tests.h"
#include "ManagerInterface.h"
#include "Manager.h" // Replace with the actual implementation header

using namespace robdd;
/**
* Test fixture for ManagerInterface
* Sets up a test environment and an expected BDD for the tests where it is necesarry. 
* ROBDD used is the example done in the specification document.
*/
using ::testing::ContainerEq;
using ::testing::Gt;
using ::testing::Lt;
using ::testing::MatchesRegex;
using ::testing::StartsWith;


class ManagerInterfaceTest : public ::testing::Test {
protected:
    Manager manager; // PENDING: Set correct name for manager implementation
    const BDD_ID &trueNode = manager.True();
    const BDD_ID &falseNode = manager.False();

    std::set<BDD_node> test_bdd;
    BDD_node trueNode_test = {0, "True", 0, 0, 0};
    BDD_node falseNode_test = {1, "False", 1, 1,1};
    void SetUp() override {//
        test_bdd.insert(trueNode_test);
        test_bdd.insert(falseNode_test);//PENDING: perhaps should change to unordered set?
        //Order: ID, Label, High, Low, Top
        test_bdd.insert({2, "a", 1, 0, 2});
        test_bdd.insert({3, "b", 1, 0, 3});
        test_bdd.insert({4, "c", 1, 0, 4});
        test_bdd.insert({5, "d", 1, 0, 5});
        test_bdd.insert({6, "a+b", 1, 3, 2});
        test_bdd.insert({7, "c*d", 5, 0, 4});
        test_bdd.insert({8, "b*c*d", 7, 0, 3});
        test_bdd.insert({9, "f", 7, 8, 2});
    }

    void TearDown() override {
        // Cleanup code, if needed
    }
};

/**
 * Test1.1: Initial ROBDD creation tests
 * Expecting ROBDD to be created with True/False nodes with 1/0 IDs respectively
 * and the nodes to be constant.
 */
TEST_F(ManagerInterfaceTest, TrueFalseTest) {
    EXPECT_EQ(trueNode, 1)<<"True ID is not 1.";
    EXPECT_EQ(falseNode, 0)<<"False ID is not 0.";
    EXPECT_TRUE(manager.isConstant(trueNode))<<"True node is not constant.";
    EXPECT_TRUE(manager.isConstant(falseNode))<<"False node is not constant.";
}

/**
 * Test 2.1: Testing methods that read ROBDD: isConstant, isVariable, topVar
 * findNodes, findVars, uniqueTableSize, getTopVarName
 * Test is done by reading a sample ROBDD inserted into the manager 
 * via the insert method.
 */
TEST_F(ManagerInterfaceTest, ReadMethodsTest) {
    manager.insert(test_bdd); // PENDING: insert method to add an initial BDD to the the manager
    // std::set <BDD_ID> goodNodes = {9,8,7,5};// PENDING: IDs of the nodes in test_bdd
    // std::set <BDD_ID> badNodes = {6,4,3,2,1,0};// PENDING: IDs of the nodes in test_bdd
    // std::set <std::set<BDD_ID>> expected_nodes{
    //     {8,7,5,0,1},
    //     {7,5,0,1},
    //     {5,0,1},
    //     {0,1}
    // };
    // std::set <std::set<BDD_ID>> expected_vars{
    //     {2,3,4,5},
    //     {3,4,5},
    //     {4,5},
    //     {5}
    // };
    // std::vector <bool> expected_isConstant{
    //     false,
    //     false,
    //     false,
    //     true
    // };
    std::vector<test_node> nodesToTest{
            //Expected results: ID, expected_nodes, expected_vars, expectedisVar. expectedisConst
            {9, {8,7,5,0,1}, {2,3,4,5}, false, false},
            {8, {7,5,0,1}, {3,4,5}, false, false},
            {7, {5,0,1}, {4,5}, false, false},
            {5, {0,1}, {5}, true, false}
            };
    for (test_node node : nodesToTest) {
        std::set<BDD_ID> findNodesResult; std::set<BDD_ID> findVarsResult;
        manager.findNodes(node.id, findNodesResult);
        manager.findVars(node.id, findVarsResult);

        EXPECT_THAT(node.reachable_nodes, ContainerEq(findNodesResult)) << "findNodes failed for node ID " << node.id;
        EXPECT_THAT(node.reachable_vars, ContainerEq(findVarsResult)) << "findVars failed for node ID " << node.id;

        EXPECT_EQ(node.isVar, manager.isVariable(node.id)) << "isVariable failed for node ID " << node.id;
        EXPECT_EQ(node.isConstant, manager.isConstant(node.id)) << "isConstant failed for node ID " << node.id;
    }
    
}

/**
 * Test 3.1: Testing basic logic methods to create ROBDD: logical operations and createVar
 * Since ite and coFactors are used inside the logical operations, they are also tested here.
 * Test is done by creating a variable and executing logical operations between the variable 
 * and the constants. Conmutativeness is also tested.
 *  */

//Test for Neg
TEST_F(ManagerInterfaceTest, NegTest) {

    EXPECT_EQ(trueNode, manager.neg(falseNode)) << "neg(0) failed.";
    EXPECT_EQ(falseNode, manager.neg(trueNode)) << "neg(1) failed.";
}
// Test for AND
TEST_F(ManagerInterfaceTest, AndTest) {
    BDD_ID x = manager.createVar("x");
    
    EXPECT_EQ(x, manager.and2(x, trueNode)) << "and(x,1) failed.";
    EXPECT_EQ(falseNode, manager.and2(x, falseNode)) << "and(x,0) failed.";
    
    //Testing conmutative property of AND
    EXPECT_EQ(x, manager.and2(trueNode, x)) << "and(1,x) failed.";
    EXPECT_EQ(falseNode, manager.and2(falseNode, x)) << "and(0,x) failed.";

    
}

// Test for OR
TEST_F(ManagerInterfaceTest, OrTest) {
    BDD_ID x = manager.createVar("x");
    
    EXPECT_EQ(x, manager.or2(x, falseNode)) << "or(x,0) failed.";
    EXPECT_EQ(trueNode, manager.or2(x, trueNode)) << "or(x,1) failed.";

    // Testing commutative property of OR
    EXPECT_EQ(x, manager.or2(falseNode, x)) << "or(0,x) failed.";
    EXPECT_EQ(trueNode, manager.or2(trueNode, x)) << "or(1,x) failed.";
}

// Test for XOR
TEST_F(ManagerInterfaceTest, XorTest) {
    BDD_ID x = manager.createVar("x");
    BDD_ID nx = manager.neg(x);
    EXPECT_EQ(x, manager.xor2(x, falseNode)) << "xor(x,0) failed.";
    EXPECT_EQ(nx, manager.xor2(x, trueNode)) << "xor(x,1) failed.";

    // Testing commutative property of XOR
    EXPECT_EQ(x, manager.xor2(falseNode, x)) << "xor(0,x) failed.";
    EXPECT_EQ(nx, manager.xor2(trueNode, x)) << "xor(1,x) failed.";
}

// Test for NAND
TEST_F(ManagerInterfaceTest, NandTest) {
    BDD_ID x = manager.createVar("x");
    BDD_ID nx = manager.neg(x);

    EXPECT_EQ(nx, manager.nand2(x, trueNode)) << "nand(x,1) failed.";
    EXPECT_EQ(trueNode, manager.nand2(x, falseNode)) << "nand(x,0) failed.";

    // Testing commutative property of NAND
    EXPECT_EQ(nx, manager.nand2(trueNode, x)) << "nand(1,x) failed.";
    EXPECT_EQ(trueNode, manager.nand2(falseNode, x)) << "nand(0,x) failed.";
}

// Test for NOR
TEST_F(ManagerInterfaceTest, NorTest) {
    BDD_ID x = manager.createVar("x");
    BDD_ID nx = manager.neg(x);

    EXPECT_EQ(nx, manager.nor2(x, falseNode)) << "nor(x,0) failed.";
    EXPECT_EQ(falseNode, manager.nor2(x, trueNode)) << "nor(x,1) failed.";

    // Testing commutative property of NOR
    EXPECT_EQ(nx, manager.nor2(falseNode, x)) << "nor(0,x) failed.";
    EXPECT_EQ(falseNode, manager.nor2(trueNode, x)) << "nor(1,x) failed.";
}

// Test for XNOR
TEST_F(ManagerInterfaceTest, XnorTest) {
    BDD_ID x = manager.createVar("x");
    BDD_ID nx = manager.neg(x);

    EXPECT_EQ(nx, manager.xnor2(x, falseNode)) << "xnor(x,0) failed.";
    EXPECT_EQ(x, manager.xnor2(x, trueNode)) << "xnor(x,1) failed.";

    // Testing commutative property of XNOR
    EXPECT_EQ(nx, manager.xnor2(falseNode, x)) << "xnor(0,x) failed.";
    EXPECT_EQ(x, manager.xnor2(trueNode, x)) << "xnor(1,x) failed.";
}







// Test for topVar
TEST_F(ManagerInterfaceTest, TopVarTest) {
    BDD_ID var = manager.createVar("x");
    EXPECT_EQ(manager.topVar(var), var);
}

// Test for logical operations
//This tests only check commutativity and basic properties
//Will only be equal if the implementation is canonical (ROBDD) at start.
//Doesn't check for the implementation of the operations themselves.
//Should perhaps make a test for each fo the logical functions?
//Or use separate variables for each and try them in the same test

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
  }