#ifndef VDSPROJECT_REACHABILITY_H
#define VDSPROJECT_REACHABILITY_H

#include "ReachabilityInterface.h"
#include <stdexcept>

/**
 * I changed everything from vector to set to be able to tell easier
 * wether the states/inputs are contained or not
 * Can change easily here with Ctrl+H for replace std::vector -> std::set
 * --DRMT
 * Changed back like 30min later, leave this here for the idea
 */

namespace ClassProject {

    class Reachability : public ReachabilityInterface {
        private:
            unsigned int stateSize;
            unsigned int inputSize;

            std::vector<BDD_ID> stateVars;
            std::vector<BDD_ID> notStateVars;//Not sure if necessary??
            std::vector<BDD_ID> inputVars;
            std::vector<BDD_ID> transitionFunctions;

            // BDD_ID initStateBDD;
            /**
             * Should it be this? Or should it be a vector like: {S1, nS2, S4, nS4} and such? where nS2 is not S2  
             * I will assume its the second one -DRMT
             */
            std::vector<BDD_ID> initialState;
            std::set<std::vector<BDD_ID>> reachableStates;//A set of vectors of BDD_IDs representing states -- Could be booleans
            
            void computeTransitionRelation();
            void computeReachableStates();
        public:
    
            Reachability() = delete;
            ~Reachability() = default;
    
            explicit Reachability(unsigned int stateSize, unsigned int inputSize);
    
            const std::vector<BDD_ID> &getStates() const;
    
            const std::vector<BDD_ID> &getInputs() const;
    
            bool isReachable(const std::vector<bool> &stateVector);
    
            int stateDistance(const std::vector<bool> &stateVector);
    
            void setTransitionFunctions(const std::vector<BDD_ID> &transitionFunctions);
    
            void setInitState(const std::vector<bool> &stateVector);//Cannot be a set
    
        };
}

#endif
