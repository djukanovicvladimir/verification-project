#include "Tests.h"


#include <gtest/gtest.h>
#include "Reachability.h"

using namespace ClassProject;

/**
 * Test 1.1
 * Elementary test with just one variable and no inputs
 */
TEST(ReachabilityBasic, BasicFSM) {
Reachability fsm(1,0);

// Initial state is {0}
EXPECT_TRUE(fsm.isReachable({false}));
EXPECT_FALSE(fsm.isReachable({true}));

EXPECT_EQ(fsm.stateDistance({false}),0);
EXPECT_EQ(fsm.stateDistance({true}),-1);//Check if this is the correct way to implement and test

}

/**
 * Test 1.2
 * Tests with elemntary FSM's to try to cover all the basic cases, such as identity transition, negation, input dependent transition and such.
 */
TEST(Reachability, DocExample) {
    Reachability fsm(2,0);

    auto s0 = fsm.getStates()[0];
    auto s1 = fsm.getStates()[1];

    auto ns1 = fsm.neg(s1);

    fsm.setTransitionFunctions({ns1, s0});
    fsm.setInitState({false,false});

    EXPECT_EQ(fsm.stateDistance({false,false}),0);
    EXPECT_EQ(fsm.stateDistance({true,false}),1);
    EXPECT_EQ(fsm.stateDistance({true,true}),2);
    EXPECT_EQ(fsm.stateDistance({false,true}),3);
}


TEST(Reachability, IdentityTransition) {
    Reachability fsm(1,0);

    auto s = fsm.getStates()[0];
    fsm.setTransitionFunctions({s});
    fsm.setInitState({false});

    EXPECT_TRUE(fsm.isReachable({false}));
    EXPECT_FALSE(fsm.isReachable({true}));
    EXPECT_EQ(fsm.stateDistance({true}), -1);
}


TEST(Reachability, InputDependentFSM) {
    Reachability fsm(1,1);

    auto s = fsm.getStates()[0];
    auto i = fsm.getInputs()[0];

    auto expr = fsm.xor2(s,i);

    fsm.setTransitionFunctions({expr});
    fsm.setInitState({false});

    //Check values if they're correct

    EXPECT_TRUE(fsm.isReachable({false}));
    EXPECT_TRUE(fsm.isReachable({true}));
}

/**
 * Test 2.1 
 * Check for expected exceptions
 * What other exceptions can appear?
 */

TEST(ReachabilityErrors, InitStateWrongSize) {
    Reachability fsm(2,0);
    EXPECT_THROW(fsm.setInitState({true}), std::invalid_argument);   
}

TEST(ReachabilityErrors, TransitionFunctionWrongSize) {
    Reachability fsm(2,0);
    EXPECT_THROW(fsm.setTransitionFunctions({fsm.getStates()[0]}),
                std::invalid_argument);  
}

TEST(ReachabilityErrors, InvalidBDDID) {
    Reachability fsm(1,0);
}
 
 /**
  * 3.1
  * Test with a full FSM
  */
 TEST(Reachability, FullCycleFSM) {
    Reachability fsm(2,0);
    auto s0 = fsm.getStates()[0];
    auto s1 = fsm.getStates()[1];

    // Next state: s0' = not(s0), s1' = not(s1)
    fsm.setTransitionFunctions({fsm.neg(s0), fsm.neg(s1)});
    fsm.setInitState({false, false});

    EXPECT_TRUE(fsm.isReachable({false, false}));
    EXPECT_FALSE(fsm.isReachable({true, false}));
    EXPECT_FALSE(fsm.isReachable({false, true}));
    EXPECT_TRUE(fsm.isReachable({true, true}));
}

TEST(Reachability, ToggleWithInput) {
    Reachability fsm(1,1);
    auto s = fsm.getStates()[0];
    auto i = fsm.getInputs()[0];

    // Next state: s' = xor(s, i)
    fsm.setTransitionFunctions({fsm.xor2(s, i)});
    fsm.setInitState({false});

    // Try all input sequences (simulate manually)
    EXPECT_TRUE(fsm.isReachable({false}));
    EXPECT_TRUE(fsm.isReachable({true}));
    EXPECT_EQ(fsm.stateDistance({true}), 1); // One input toggle
}

TEST(Reachability, LargeFSM) {
    Reachability fsm(4,0);
    std::vector<BDD_ID> states = fsm.getStates();
    fsm.setTransitionFunctions(states); // Identity

    std::vector<bool> allFalse(4, false);
    std::vector<bool> allTrue(4, true);

    fsm.setInitState(allFalse);

    EXPECT_TRUE(fsm.isReachable(allFalse));
    EXPECT_FALSE(fsm.isReachable(allTrue));
}

TEST(ReachabilityErrors, InputVarOutOfBounds) {
    Reachability fsm(1,1);
    EXPECT_THROW(fsm.getInputs().at(1), std::out_of_range);
}

TEST(ReachabilityErrors, StateVarOutOfBounds) {
    Reachability fsm(1,0);
    EXPECT_THROW(fsm.getStates().at(1), std::out_of_range);
}

TEST(Reachability, StateDistanceUnreachable) {
    Reachability fsm(2,0);
    auto s0 = fsm.getStates()[0];
    auto s1 = fsm.getStates()[1];

    // Next state always {false, false}
    fsm.setTransitionFunctions({fsm.False(), fsm.False()});
    fsm.setInitState({true, true});

    EXPECT_EQ(fsm.stateDistance({true, true}), 0);
    EXPECT_EQ(fsm.stateDistance({false, false}), 1);
    EXPECT_EQ(fsm.stateDistance({true, false}), -1);
    EXPECT_EQ(fsm.stateDistance({false, true}), -1);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
