//
// Created by ludwig on 22.11.16.
//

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
     EXPECT_THROW(fsm.setInitState({true}), std::runtime_error);
 }
 
 TEST(ReachabilityErrors, TransitionFunctionWrongSize) {
     Reachability fsm(2,0);
     EXPECT_THROW(fsm.setTransitionFunctions({fsm.getStates()[0]}),
                  std::runtime_error);
 }
 
 TEST(ReachabilityErrors, InvalidBDDID) {
     Reachability fsm(1,0);
     EXPECT_THROW(fsm.setTransitionFunctions({999999}), std::runtime_error);
 }
 
 /**
  * 3.1
  * Test with a full FSM, use example from slides.
  */
int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
