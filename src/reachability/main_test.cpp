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
 * Tests with elemntary FSM's to try to cover all the basic cases, like as identity transition, negation, input dependent transition 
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
    EXPECT_THROW(fsm.setInitState({true, true, true}), std::invalid_argument);   
}

TEST(ReachabilityErrors, TransitionFunctionWrongSize) {
    Reachability fsm(2,0);
    EXPECT_THROW(fsm.setTransitionFunctions({fsm.getStates()[0]}),
                std::invalid_argument);  
    EXPECT_THROW(fsm.setTransitionFunctions({fsm.getStates()[0], fsm.getStates()[0], fsm.getStates()[0]}),
                std::invalid_argument);                  
}

TEST(ReachabilityErrors, isReachableWrongSize) {
    Reachability fsm(2,0);
    EXPECT_THROW(fsm.isReachable({true}), std::invalid_argument);
    EXPECT_THROW(fsm.isReachable({true, false, true}), std::invalid_argument);
}

TEST(ReachabilityErrors, stateDistanceWrongSize) {
    Reachability fsm(2,0);
    EXPECT_THROW(fsm.stateDistance({true}), std::invalid_argument);
    EXPECT_THROW(fsm.stateDistance({true, false, true}), std::invalid_argument);
}

TEST(ReachabilityErrors, NoInitialStates) {
    EXPECT_THROW(Reachability fsm(0,0), std::invalid_argument);
}

TEST(ReachabilityErrors, InputVarOutOfBounds) {
    Reachability fsm(1,1);
    EXPECT_THROW(fsm.getInputs().at(1), std::out_of_range);
}

TEST(ReachabilityErrors, StateVarOutOfBounds) {
    Reachability fsm(1,0);
    EXPECT_THROW(fsm.getStates().at(1), std::out_of_range);
}
 
 /**
  * 3.1
  * Test with a simple FSMs changing initial, or using inputs
  */
 TEST(Reachability, FullCycleFSM) {
    Reachability fsm(2,0);
    auto s0 = fsm.getStates()[0];
    auto s1 = fsm.getStates()[1];

    // Next state: s0' = not(s0), s1' = not(s1)
    fsm.setTransitionFunctions({fsm.neg(s0), fsm.neg(s1)});
    fsm.setInitState({true, false});

    EXPECT_TRUE(fsm.isReachable({true, false}));
    EXPECT_FALSE(fsm.isReachable({true, true}));
    EXPECT_FALSE(fsm.isReachable({false, false}));
    EXPECT_TRUE(fsm.isReachable({false, true}));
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

/**
 * 4.1
 * A more complex FSM with two inputs, two state bits (taken from class slides)
 */

 TEST(Reachability, MultipleInputStateFSM) {
    Reachability fsm(2,2);
    auto s = fsm.getStates();
    auto x = fsm.getInputs();

    auto or0 = fsm.or2(s[0], s[1]);// pr0 = s0+s1
    auto d0 = fsm.and2(fsm.neg(x[0]), or0);//d0 = not(x0)(s0+s1)

    auto or1 = fsm.or2(x[0], or0);// or1 = x0 + s0 + s1
    auto d1 = fsm.and2(x[1], or1);//d1 = x1(x0 + s0 + s1)

    fsm.setTransitionFunctions({d0, d1});
    
    // fsm.setInitState({false, false});

    EXPECT_TRUE(fsm.isReachable({false, false}));
    EXPECT_TRUE(fsm.isReachable({false, true}));
    
}


int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
