#ifndef VDSPROJECT_REACHABILITY_H
#define VDSPROJECT_REACHABILITY_H

#include "ReachabilityInterface.h"
#include <stdexcept>
#include <vector>

/**
 * Notes on the representation: 
 * - We represent sets of states symbolically using a BDD:
 *     cS(s) is the characteristic function of a state set S.
 *
 * - A single concrete state (e.g. 0101...) is represented as a BDD: (¬s0 ∧ s1 ∧ ¬s2 ∧ s3 ...)
 *
 * - Reachable states are NOT stored explicitly (no std::set of vectors),
 *   because that defeats the purpose of symbolic traversal.
 *   Instead we store:reachableBDD  == cR(s)
 */

namespace ClassProject {

    class Reachability : public ReachabilityInterface {
        private:
            unsigned int stateSize;
            unsigned int inputSize;

            // Current state variables s
            std::vector<BDD_ID> stateVars;

            // Convenience: ¬s_i = neg(s_i)
            std::vector<BDD_ID> notStateVars; 

            // Input variables x
            std::vector<BDD_ID> inputVars;

            // Next state variables s' (successor state)
            std::vector<BDD_ID> nextStateVars;

            // δ_i(s,x) as BDDs (one per next-state bit)
            std::vector<BDD_ID> transitionFunctions;

            /**
             *   initialState   : vector of literals (optional / debugging style)
             *   initStateBDD   : the characteristic function cS0(s)
             */
            std::vector<BDD_ID> initialState;
            BDD_ID initStateBDD{0};     // cS0(s)

            /**
             * Transition relation τ(s,x,s'):
             * τ(s,x,s') = ∧_i ( (s'_i ∧ δ_i(s,x)) ∨ (¬s'_i ∧ ¬δ_i(s,x)) )
             */
            BDD_ID transitionRelation{0};

            /**
             * Reachable state space:
             * reachableBDD is the characteristic function cR(s) of all reachable states.
             */
            BDD_ID reachableBDD{0};

            // existential quantification
            BDD_ID exists(BDD_ID f, BDD_ID var);

            // BDD for exactly one concrete state assignment 
            BDD_ID bddForSingleState(const std::vector<bool> &stateVector);

            // Compute IMG(from) with τ and ∃-quantification, then rename s' -> s
            BDD_ID computeImage(BDD_ID from);

            // Build τ(s,x,s') from transitionFunctions δ_i(s,x)
            void computeTransitionRelation();

            // Fixed point computation for reachableBDD (symbolic FSM traversal)
            void computeReachableStates();

            BDD_ID renameStateVars(BDD_ID f);

        public:
            Reachability() = delete;
            ~Reachability() = default;

            explicit Reachability(unsigned int stateSize, unsigned int inputSize);

            const std::vector<BDD_ID> &getStates() const;
            const std::vector<BDD_ID> &getInputs() const;

            // is a concrete state in cR(s)?
            bool isReachable(const std::vector<bool> &stateVector);

            // shortest distance (#transitions) from init to that state, or -1
            int stateDistance(const std::vector<bool> &stateVector);

            // sets δ_i(s,x), recomputes τ and reachableBDD
            void setTransitionFunctions(const std::vector<BDD_ID> &transitionFunctions);

            // sets initial state cube, recomputes reachableBDD
            void setInitState(const std::vector<bool> &stateVector);
    };
}

#endif
