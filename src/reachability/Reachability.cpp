#include "Reachability.h"

namespace ClassProject {

    BDD_ID Reachability::exists(BDD_ID f, BDD_ID var) {
        // ∃var f = f|var=1 + f|var=0   
        return or2(coFactorTrue(f, var), coFactorFalse(f, var));
    }

    BDD_ID Reachability::bddForSingleState(const std::vector<bool> &stateVector) {
        if (stateVector.size() != stateSize) {
            throw std::invalid_argument("State vector size does not match number of state variables");
        }

        // characteristic function of ONE concrete state:
        // cube(s) = ∧_i (s_i if bit=1 else ¬s_i)
        BDD_ID cube = True();
        for (unsigned int i = 0; i < stateSize; ++i) {
            cube = and2(cube, stateVector[i] ? stateVars[i] : notStateVars[i]);
        }
        return cube;
    }

    void Reachability::computeTransitionRelation() {
        // τ(s,x,s') = ∧_i ( (s'_i ∧ δ_i) ∨ (¬s'_i ∧ ¬δ_i) )

        BDD_ID tau = True();
        for (unsigned int i = 0; i < stateSize; ++i) {
            BDD_ID sp = nextStateVars[i];
            BDD_ID delta = transitionFunctions[i];

            BDD_ID term1 = and2(sp, delta);
            BDD_ID term2 = and2(neg(sp), neg(delta));
            tau = and2(tau, or2(term1, term2));
        }
        transitionRelation = tau;
    }

    BDD_ID Reachability::computeImage(BDD_ID from) {
        // Image computation from slides:
        // img(s') = ∃x ∃s ( cFrom(s) ∧ τ(s,x,s') )
        BDD_ID tmp = and2(from, transitionRelation);

        // ∃ over current-state vars s
        for (auto s : stateVars) {
            tmp = exists(tmp, s);
        }
        // ∃ over inputs x (important if the FSM has inputs)
        for (auto x : inputVars) {
            tmp = exists(tmp, x);
        }

        // tmp is now img(s') (depends on s' only).
        // We implement renaming by enforcing equality between s and s' and then ∃-eliminating s'.
        BDD_ID eq = True();
        for (unsigned int i = 0; i < stateSize; ++i) {
            eq = and2(eq, xnor2(stateVars[i], nextStateVars[i])); 
        }

        BDD_ID renamed = and2(eq, tmp);

        // eliminate s' to obtain a BDD over current-state vars s
        for (auto sp : nextStateVars) {
            renamed = exists(renamed, sp);
        }

        return renamed; // img(s)
    }

    void Reachability::computeReachableStates() {
        // Symbolic traversal fixed-point as in slides (symb_compute_reachable_states)
        computeTransitionRelation();

        BDD_ID cR_it = initStateBDD;

        while (true) {
            BDD_ID cR = cR_it;
            BDD_ID imgR = computeImage(cR);
            cR_it = or2(cR, imgR);

            // fixed point check is cheap because ROBDDs are canonical:
            if (cR_it == cR) {
                reachableBDD = cR;
                return;
            }
        }
    }

    Reachability::Reachability(unsigned int stateSize, unsigned int inputSize)
        : ReachabilityInterface(stateSize, inputSize),
          stateSize(stateSize),
          inputSize(inputSize) {

        if (stateSize == 0) {
            throw std::invalid_argument("stateSize must be greater than zero");
        }

        // Create current-state variables s0..s(n-1)
        for (unsigned int i = 0; i < stateSize; ++i) {
            BDD_ID s = createVar("s" + std::to_string(i));
            stateVars.push_back(s);
            notStateVars.push_back(neg(s)); // IMPORTANT: ¬s_i is NOT a new variable
        }

        // Create next-state variables s'0..s'(n-1)
        // (name doesn't matter as long as they are distinct variables)
        for (unsigned int i = 0; i < stateSize; ++i) {
            BDD_ID sp = createVar("sp" + std::to_string(i));
            nextStateVars.push_back(sp);
        }

        // Create inputs x0..x(m-1)
        for (unsigned int i = 0; i < inputSize; ++i) {
            inputVars.push_back(createVar("x" + std::to_string(i)));
        }

        // Default initial state: all false
        setInitState(std::vector<bool>(stateSize, false));

        // Default δ_i(s,x) = s_i (identity)
        setTransitionFunctions(stateVars);
    }

    const std::vector<BDD_ID> &Reachability::getStates() const {
        return stateVars;
    }

    const std::vector<BDD_ID> &Reachability::getInputs() const {
        return inputVars;
    }

    void Reachability::setTransitionFunctions(const std::vector<BDD_ID> &transitionFunctions) {
        if (transitionFunctions.size() != stateSize) {
            throw std::invalid_argument("Transition functions vector size does not match number of state variables");
        }

        this->transitionFunctions = transitionFunctions;

        // Has to calculate transition relation and compute reachable states
        computeReachableStates();
    }

    void Reachability::setInitState(const std::vector<bool> &stateVector) {
        if (stateVector.size() != stateSize) {
            throw std::invalid_argument("Initial state vector size does not match number of state variables");
        }

        // Store as "literal list" (optional, but your comments mentioned it)
        initialState.clear();
        for (unsigned int i = 0; i < stateSize; ++i) {
            initialState.push_back(stateVector[i] ? stateVars[i] : notStateVars[i]);
        }

        // Characteristic function cS0(s)
        initStateBDD = bddForSingleState(stateVector);

        // Recompute reachability (if δ already set)
        if (!transitionFunctions.empty()) {
            computeReachableStates();
        }
    }

    bool Reachability::isReachable(const std::vector<bool> &stateVector) {
        /**
         * Earlier you wrote:
         * "this function will just be evaluating the BDD_ID of characteristic function with the stateVector"
         * That's exactly right — we evaluate reachableBDD under the given assignment.
         */
        if (stateVector.size() != stateSize) {
            throw std::invalid_argument("State vector size does not match number of state variables");
        }

        BDD_ID f = reachableBDD;

        // Evaluate by cofactoring down the assignment
        for (unsigned int i = 0; i < stateSize; ++i) {
            f = stateVector[i] ? coFactorTrue(f, stateVars[i])
                               : coFactorFalse(f, stateVars[i]);
        }

        return f == True();
    }

    int Reachability::stateDistance(const std::vector<bool> &stateVector) {
        if (stateVector.size() != stateSize) {
            throw std::invalid_argument("State vector size does not match number of state variables");
        }

        // If not reachable at all => -1
        BDD_ID target = bddForSingleState(stateVector);
        if (and2(reachableBDD, target) == False()) {
            return -1;
        }

        // Symbolic BFS:
        // frontier_0 = S0
        // frontier_{k+1} = IMG(frontier_k) \ visited
        BDD_ID visited = initStateBDD;
        BDD_ID frontier = initStateBDD;
        int dist = 0;

        while (frontier != False()) {
            if (and2(frontier, target) != False()) {
                return dist;
            }

            BDD_ID img = computeImage(frontier);
            frontier = and2(img, neg(visited));
            visited = or2(visited, frontier);
            ++dist;
        }

        // Should not happen since we checked reachableBDD above
        return -1;
    }

} // namespace ClassProject
