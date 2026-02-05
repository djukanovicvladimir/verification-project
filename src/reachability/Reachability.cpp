#include "Reachability.h"


namespace ClassProject {
    
    Reachability::Reachability(unsigned int stateSize, unsigned int inputSize)
    : ReachabilityInterface(stateSize, inputSize),
    stateSize(stateSize), inputSize(inputSize) {
        if (stateSize == 0) {
            throw std::invalid_argument("stateSize must be greater than zero");
        }

        for (unsigned int i = 0; i < stateSize; ++i) {
            BDD_ID var = createVar("s" + std::to_string(i));
            BDD_ID notVar = createVar("ns" + std::to_string(i));
            stateVars.push_back(var);
            notStateVars.push_back(notVar);
        }

        for (unsigned int i = 0; i < inputSize; ++i) {
            BDD_ID var = createVar("x" + std::to_string(i));
            inputVars.push_back(var);
        }

        setInitState(std::vector<bool>(stateSize, false)); // Default initial state: all false

        setTransitionFunctions(stateVars); // Default identity transition functions
        //Should compute transition relation and reachable states
        computeReachableStates();

    }


    const std::vector<BDD_ID> &Reachability::getStates() const{
        return stateVars;
    }
    
    const std::vector<BDD_ID> &Reachability::getInputs() const{
        return inputVars;
    }

    bool Reachability::isReachable(const std::vector<bool> &stateVector){
/**
 * We're gonna change reachableStates to be the BDD_ID of the characteristic function of the reachable states
 * so this function will just be evaluating the BDD_ID of characteristic function with the stateVector
 */
        if(stateVector.size() != stateSize){
            throw std::invalid_argument("State vector size does not match number of state variables");
        }

        std::vector<BDD_ID> stateToFinde;
        int i=0;
        for(auto bit : stateVector){
            if(stateVector[i]){
                stateToFinde.push_back(stateVars[i]);
            } else {
                stateToFinde.push_back(notStateVars[i]);                
            }
            i++;
        }

        if(reachableStates.find(stateToFinde) != reachableStates.end()){//Check wether stateVector is included in reachableStates
            return true;
        }

        return false;
    }
    
    


    void Reachability::setTransitionFunctions(const std::vector<BDD_ID> &transitionFunctions){
        if(transitionFunctions.size() != stateSize){
            throw std::invalid_argument("Transition functions vector size does not match number of state variables");
        }
        this->transitionFunctions = transitionFunctions;
        computeReachableStates();
    }

    void Reachability::setInitState(const std::vector<bool> &initialState){
        
        if(initialState.size() != stateSize){
            throw std::invalid_argument("Initial state vector size does not match number of state variables");
        }

        int i=0;
        for(auto val : initialState){
            if(val != true && val != false){
                throw std::invalid_argument("Initial state vector must contain only boolean values");
            }

            if(val){//Saves vector of BDD_ID's representing the initial state with s0 or not-s0
                this->initialState.push_back(stateVars[i]);
            } else {
                this->initialState.push_back(notStateVars[i]);
            }
            i++;
        }
        
        computeReachableStates();
    }
}