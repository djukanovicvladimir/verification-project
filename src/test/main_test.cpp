#include "gtest/gtest.h"
#include "ManagerInterface.h"
#include "Manager.h" // Replace with the actual implementation header

using namespace ClassProject;

// Test fixture for ManagerInterface
class ManagerInterfaceTest : public ::testing::Test {
protected:
    Manager manager; // Set correct name for manager implementation

    void SetUp() override {
        // Setup code, if needed
    }

    void TearDown() override {
        // Cleanup code, if needed
    }
};

//Integration level tests are missing, only some unit tests written?
//Is there a way to test some functions independently of the others?


// Test for createVar
TEST_F(ManagerInterfaceTest, CreateVarTest) {
    BDD_ID var = manager.createVar("x");
    EXPECT_TRUE(manager.isVariable(var));
}

// Test for True and False
TEST_F(ManagerInterfaceTest, TrueFalseTest) {
    EXPECT_TRUE(manager.isConstant(manager.True()));
    EXPECT_TRUE(manager.isConstant(manager.False()));
    EXPECT_NE(manager.True(), manager.False());
}

// Test for isConstant
TEST_F(ManagerInterfaceTest, IsConstantTest) {
    EXPECT_TRUE(manager.isConstant(manager.True()));
    EXPECT_TRUE(manager.isConstant(manager.False()));
}

// Test for isVariable
TEST_F(ManagerInterfaceTest, IsVariableTest) {
    BDD_ID var = manager.createVar("x");
    EXPECT_TRUE(manager.isVariable(var));
    EXPECT_FALSE(manager.isVariable(manager.True()));
}

// Test for topVar
TEST_F(ManagerInterfaceTest, TopVarTest) {
    BDD_ID var = manager.createVar("x");
    EXPECT_EQ(manager.topVar(var), var);
}

// Test for ite
// Doesn't check the implementation of the function itself
TEST_F(ManagerInterfaceTest, IteTest) {
    BDD_ID x = manager.createVar("x");
    BDD_ID y = manager.createVar("y");
    BDD_ID z = manager.createVar("z");
    BDD_ID result = manager.ite(x, y, z);
    EXPECT_NE(result, manager.True());
    EXPECT_NE(result, manager.False());
}

// Test for coFactorTrue and coFactorFalse
//Doesn't check for the implementation of the function itself
TEST_F(ManagerInterfaceTest, CoFactorTest) {
    BDD_ID x = manager.createVar("x");
    BDD_ID y = manager.createVar("y");
    BDD_ID f = manager.and2(x, y);
    EXPECT_EQ(manager.coFactorTrue(f, x), y);
    EXPECT_EQ(manager.coFactorFalse(f, x), manager.False());
}

// Test for logical operations
//This tests only check commutativity and basic properties
//Will only be equal if the implementation is canonical (ROBDD) at start.
//Doesn't check for the implementation of the operations themselves.
//Should perhaps make a test for each fo the logical functions?
//Or use separate variables for each and try them in the same test
TEST_F(ManagerInterfaceTest, LogicalOperationsTest) {
    BDD_ID x = manager.createVar("x");
    BDD_ID y = manager.createVar("y");

    EXPECT_EQ(manager.and2(x, y), manager.and2(y, x));
    EXPECT_EQ(manager.or2(x, y), manager.or2(y, x));
    EXPECT_EQ(manager.xor2(x, y), manager.xor2(y, x));
    EXPECT_EQ(manager.nand2(x, y), manager.neg(manager.and2(x, y)));
    EXPECT_EQ(manager.nor2(x, y), manager.neg(manager.or2(x, y)));
    EXPECT_EQ(manager.xnor2(x, y), manager.neg(manager.xor2(x, y)));
}

// Test for neg
//Same as before
TEST_F(ManagerInterfaceTest, NegTest) {
    BDD_ID x = manager.createVar("x");
    EXPECT_NE(manager.neg(x), x);
}

// Test for getTopVarName
//I don't fully understand this function
TEST_F(ManagerInterfaceTest, GetTopVarNameTest) {
    BDD_ID x = manager.createVar("x");
    EXPECT_EQ(manager.getTopVarName(x), "x");
}

// Test for findNodes
TEST_F(ManagerInterfaceTest, FindNodesTest) {
    BDD_ID x = manager.createVar("x");
    BDD_ID y = manager.createVar("y");
    BDD_ID f = manager.and2(x, y);

    std::set<BDD_ID> nodes;
    manager.findNodes(f, nodes);
    EXPECT_TRUE(nodes.find(x) != nodes.end());
    EXPECT_TRUE(nodes.find(y) != nodes.end());
}

// Test for findVars
TEST_F(ManagerInterfaceTest, FindVarsTest) {
    BDD_ID x = manager.createVar("x");
    BDD_ID y = manager.createVar("y");
    BDD_ID f = manager.and2(x, y);

    std::set<BDD_ID> vars;
    manager.findVars(f, vars);
    EXPECT_TRUE(vars.find(x) != vars.end());
    EXPECT_TRUE(vars.find(y) != vars.end());
}

// Test for uniqueTableSize
TEST_F(ManagerInterfaceTest, UniqueTableSizeTest) {
    size_t initialSize = manager.uniqueTableSize();
    manager.createVar("x");
    EXPECT_GT(manager.uniqueTableSize(), initialSize);
}

// Test for visualizeBDD
TEST_F(ManagerInterfaceTest, VisualizeBDDTest) {
    BDD_ID x = manager.createVar("x");
    std::string filepath = "bdd_visualization.dot";
    manager.visualizeBDD(filepath, x);
    // Check if the file was created (optional)
    // EXPECT_TRUE(std::filesystem::exists(filepath));
}