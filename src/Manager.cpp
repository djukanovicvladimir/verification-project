#include "Manager.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <fstream>
#include <sstream>

namespace ClassProject {

    /** 
     * @brief Copies a unique table from outside so that the method ReadMethodsTest can be performed
     * @param nodes A set of BDD_node structs to be inserted.
    */
    void Manager::insert(std::set<BDD_node> nodes){
        // Find the largest ID
        
        /**
         * Probably unneeded 
         *  */ 

        // BDD_ID max_id = 0;
        // for (const auto &bn : nodes) {
        //     if (bn.id > max_id) {
        //         max_id = bn.id;
        //     }
        // }

        // // Resize table if needed
        // if (uniqueTable.size() <= max_id) {
        //     uniqueTable.resize(max_id + 1);
        // }

        // Copy each node into its exact position
        for (const auto &bn : nodes) {
            uniqueTable.insert({bn.id, Node{bn.high, bn.low, bn.top}});
            reverseUniqueTable.insert({Node{bn.high, bn.low, bn.top}, bn.id});
            labelTable.insert({bn.label, bn.id});
            // uniqueTable[bn.id].high   = bn.high;
            // uniqueTable[bn.id].low    = bn.low;
            // uniqueTable[bn.id].topVar = bn.top;

            // if (!bn.label.empty()) {
            //     labelMap[bn.label] = bn.id;
            // }
        }
}

    /**
     * @brief Creates a new variable node with the given string label.
     * @param label The label of the variable to create.
     * @return The BDD_ID of the created or existing variable.
     */
    BDD_ID Manager::createVar(const std::string &label) {
        /**
         * Probably unneeded 
         *  */ 

        // // Check if variable already exists
        // if (labelMap.find(label) != labelMap.end()) {
        //     return labelMap[label];   
        // }

        
        // uniqueTable.push_back(Node{true_id, false_id, id});
        // labelMap[label] = id;
        if (labelTable.find(label) == labelTable.end()) {
            BDD_ID id = uniqueTable.size();
            auto [it, result] = uniqueTable.insert({id, Node{true_id, false_id, id}});
            reverseUniqueTable.insert({Node{true_id, false_id, id}, id});
            labelTable.insert({label, id});
            return id;
        }
        else {
            return labelTable[label];
        }
        
    }

    /**
     * @brief Returns the ID representing terminal case True (1)
     * @return The BDD_ID of True node.
     */
    const BDD_ID &Manager::True() {
        return true_id;
    }

    /**
     * @brief Returns the ID representing terminal case False (0)
     * @return The BDD_ID of False node.
     */
    const BDD_ID &Manager::False() {
        return false_id;
    }

    /**
     * @brief Checks whether the given ID is terminal case (True or False)
     * @param f The BDD_ID to check.
     * @return true if f is terminal, false otherwise.
     */
    bool Manager::isConstant(BDD_ID f) {
        if (f == true_id || f == false_id)
            return true;
        else
            return false;
    }

    /**
     * @brief Checks if the given ID is variable node
     * @param x The BDD_ID to check.
     * @return true if x is a variable node, false otherwise.
     */
    bool Manager::isVariable(BDD_ID x) {
        const Node& n = uniqueTable[x];
        if((n.topVar == x) && (n.low == false_id) && (n.high == true_id)) {
            return true;   
        }
        else {
            return false;
        }
    }

    /**
     * @brief Returns the ID of the top variable of the given node
     * @param f The BDD_ID of the node.
     * @return The BDD_ID of the top variable.
     */
    BDD_ID Manager::topVar(BDD_ID f) {
        return uniqueTable[f].topVar;
    }

    /**
     * @brief Implements the If-Then-Else (ITE) operation.
     * @param i The BDD_ID of the 'if' branch node.
     * @param t The BDD_ID of the 'then' branch node.
     * @param e The BDD_ID of the 'else' branch node.
     * @return The BDD_ID of the resulting node after applying ITE.
     */
    BDD_ID Manager::ite(BDD_ID i, BDD_ID t, BDD_ID e) {
        // Check computed table first (O(1) lookup)
        std::string cacheKey = makeComputedKey(i, t, e);
        auto it = computedTable.find(cacheKey);
        if (it != computedTable.end()) {
            return it->second;
        }

        // Check for terminal cases
        BDD_ID result;
        if (i == true_id) {
            result = t;
        } else if (i == false_id) {
            result = e;
        } else if (t == e) {
            result = t;
        } else if (t == true_id && e == false_id) {
            result = i;
        } else {
            // Check whether the node is a constant, if so assign it a ID
            // If not, get its top variable
            BDD_ID vi = isConstant(i) ? uniqueTable.size() : topVar(i);
            BDD_ID vt = isConstant(t) ? uniqueTable.size() : topVar(t);
            BDD_ID ve = isConstant(e) ? uniqueTable.size() : topVar(e);

            // Select the top var among the three
            BDD_ID v = std::min({vi, vt, ve});  

            // Compute cofactors
            BDD_ID i_low  = coFactorFalse(i, v);
            BDD_ID i_high = coFactorTrue (i, v);

            BDD_ID t_low  = coFactorFalse(t, v);
            BDD_ID t_high = coFactorTrue (t, v);

            BDD_ID e_low  = coFactorFalse(e, v);
            BDD_ID e_high = coFactorTrue (e, v);

            BDD_ID low  = ite(i_low,  t_low,  e_low);
            BDD_ID high = ite(i_high, t_high, e_high);
        
            if (low == high) {
                result = low;
            } else {
                // Uniqueness check 
                result = findOrCreateNode(v, low, high);
            }
        }

        // Store result in computed table before returning
        computedTable[cacheKey] = result;
        return result;
    }

    /**
     * @brief Computes the cofactor of f with respect to variable x being True.
     * @param f The BDD_ID of the function node.
     * @param x The BDD_ID of the variable node.
     * @return The BDD_ID of the cofactored node.
     */
    BDD_ID Manager::coFactorTrue(BDD_ID f, BDD_ID x) {
        if (isConstant(f)) 
            return f;

        // Get the top variable of f
        const Node& node = uniqueTable[f];
        BDD_ID v = node.topVar;  

        // Already at the top of this node
        if (x == v) {
            return node.high;
        }
        // x doesn't appear in f
        if (x < v) {
            return f;
        }
        
        // x > v, need to go deeper
        BDD_ID low_cf  = coFactorTrue(node.low,  x);
        BDD_ID high_cf = coFactorTrue(node.high, x);

        // Build new node with cofactored branches
        return ite(v, high_cf, low_cf);
    }

    /** 
     * @brief Computes the cofactor of f with respect to variable x being False.
     * @param f The BDD_ID of the function node.
     * @param x The BDD_ID of the variable node.
     * @return The BDD_ID of the cofactored node.
     */
    BDD_ID Manager::coFactorFalse(BDD_ID f, BDD_ID x) {
        if (isConstant(f)) {
            return f;
        }

        const Node& node = uniqueTable[f];
        BDD_ID v = node.topVar;  

        if (x == v) {
            return node.low;
        }
        if (x < v) { 
            return f;
        }

        BDD_ID low_cf  = coFactorFalse(node.low,  x);
        BDD_ID high_cf = coFactorFalse(node.high, x);

        return ite(v, high_cf, low_cf);
    }

    /**
     * @brief Computes the cofactor of f with respect to its top variable being True.
     * @param f The BDD_ID of the function node.
     * @return The BDD_ID of the cofactored node.
     */
    BDD_ID Manager::coFactorTrue(BDD_ID f) {
        if (isConstant(f)) {
            return f;
        }

        const Node& node = uniqueTable[f];
        return node.high;
    }

    /**
     * @brief Computes the cofactor of f with respect to its top variable being False.
     * @param f The BDD_ID of the function node.
     * @return The BDD_ID of the cofactored node.
     */
    BDD_ID Manager::coFactorFalse(BDD_ID f) {
        if (isConstant(f)) {
            return f;
        }

        const Node& node = uniqueTable[f];
        return node.low;
    }

    /**
     * @brief Creates a new node or finds an existing one in the unique table.
     * @param topVar The BDD_ID of the top variable.
     * @param low The BDD_ID of the low branch.
     * @param high The BDD_ID of the high branch.
     * @return The BDD_ID of the found or created node.
     */
    BDD_ID Manager::findOrCreateNode(BDD_ID topVar, BDD_ID low, BDD_ID high) {
        // Go through nodes in the table, check if a node with these exact properties already exists
        /**
         * Biggest efficiecny change from changing container type?
         * Current: O(n) search through vector
         * Better: O(1) lookup with unordered_map using a hash of (topVar, low, high) as key
         * Important change.
         */
        // for (BDD_ID id = 0; id < uniqueTable.size(); ++id) {
        //     const Node& n = uniqueTable[id];
        //     if (n.topVar == topVar && n.low == low && n.high == high) {
        //         return id; 
        //     }
        // }

        if(reverseUniqueTable.find(Node{high, low, topVar}) != reverseUniqueTable.end()) {
            return reverseUniqueTable[Node{high, low, topVar}];
        }
        else {
            BDD_ID id = uniqueTable.size();
            uniqueTable.insert({id, Node{high, low, topVar}});
            reverseUniqueTable.insert({Node{high, low, topVar},id});
            labelTable.insert({std::to_string(id), id});
            return id;
        }
        // If no match found, create a new node and add it to the table
        
}

    /**
     * @brief Implements the logical AND operation.
     * @param a The BDD_ID of the first operand.
     * @param b The BDD_ID of the second operand.
     * @return The BDD_ID of the result of a AND b.
     */
    BDD_ID Manager::and2(BDD_ID a, BDD_ID b) {
        return ite(a, b, false_id);
    }

    /**
     * @brief Implements the logical OR operation.
     * @param a The BDD_ID of the first operand.
     * @param b The BDD_ID of the second operand.
     * @return The BDD_ID of the result of a OR b.
     */
    BDD_ID Manager::or2(BDD_ID a, BDD_ID b) {
        return ite(a, true_id, b);
    }

    /**
     * @brief Implements the logical XOR operation.
     * @param a The BDD_ID of the first operand.
     * @param b The BDD_ID of the second operand.
     * @return The BDD_ID of the result of a XOR b.
     */
    BDD_ID Manager::xor2(BDD_ID a, BDD_ID b) {
        return ite(a, neg(b), b);
    }

    /**
     * @brief Implements the logical NEGATION operation.
     * @param a The BDD_ID of the operand.
     * @return The BDD_ID of the result of NOT a.
     */
    BDD_ID Manager::neg(BDD_ID a) {
        return ite(a, false_id, true_id);
    }

    /**
     * @brief Implements the logical NAND operation.
     * @param a The BDD_ID of the first operand.
     * @param b The BDD_ID of the second operand.
     * @return The BDD_ID of the result of a NAND b.
     */
    BDD_ID Manager::nand2(BDD_ID a, BDD_ID b) {
        return ite(a, neg(b), true_id);
    }

    /**
     * @brief Implements the logical NOR operation.
     * @param a The BDD_ID of the first operand.
     * @param b The BDD_ID of the second operand.
     * @return The BDD_ID of the result of a NOR b.
     */
    BDD_ID Manager::nor2(BDD_ID a, BDD_ID b) {
        return ite(a, false_id, neg(b));
    }

    /**
     * @brief Implements the logical XNOR operation.
     * @param a The BDD_ID of the first operand.
     * @param b The BDD_ID of the second operand.
     * @return The BDD_ID of the result of a XNOR b.
     */
    BDD_ID Manager::xnor2(BDD_ID a, BDD_ID b) {
        return ite(a, b, neg(b));
    }

    /**
     * @brief Retrieves the label of the top variable of the given node.
     * @param root The BDD_ID of the root.
     * @return The label of the top variable if it exists.
     */
    std::string Manager::getTopVarName(const BDD_ID &root) {
        // Get the top variable ID 
        BDD_ID topVarId = topVar(root);
        
        // Return the label for this variable ID if it exists
        /**
         * Might need to create reverseLabelTable for efficiency
         * Current: O(n) search through labelTable
         * Better: O(1) lookup with unordered_map from variable ID to label
         */
        for (const auto& pair : labelTable) {
            if (pair.second == topVarId) {
                return pair.first;  
            }
        }
        
        // If not found
        if (topVarId == 0) {
            return "False";
        }
        if (topVarId == 1) {
            return "True";
        }
        
        return "";  // Variable has no label
    }

    /**
     * @brief Finds all nodes reachable from the given root node.
     * @param root The BDD_ID of the root node.
     * @param nodes_of_root A set to store the reachable node IDs.
     */
    void Manager::findNodes(const BDD_ID &root, std::set<BDD_ID> &nodes_of_root) {
        // If root is already in the set, we've visited it
        if (nodes_of_root.count(root) > 0) {
            return;
        }
        
        // Add the current node to the set
        nodes_of_root.insert(root);
        
        // If it's a constant (terminal node), stop recursion
        if (isConstant(root)) {
            return;
        }
        
        // Get the node's successors
        const Node& node = uniqueTable[root];
        findNodes(node.high, nodes_of_root);
        findNodes(node.low, nodes_of_root);
    }

    /**
     * @brief Finds all variables reachable from the given root node.
     * @param root The BDD_ID of the root node.
     * @param vars_of_root A set to store the reachable variable IDs.
     */
    void Manager::findVars(const BDD_ID &root, std::set<BDD_ID> &vars_of_root) {
        std::set<BDD_ID> nodes_of_root;
        findNodes(root, nodes_of_root);

        for (const BDD_ID id : nodes_of_root) {
            // skip terminals
            if (isConstant(id)) {
                continue;
            }

            // get top variable for the node 
            BDD_ID tv = topVar(id);
            if (tv >= uniqueTable.size()) {
                continue;
            }
            if (isConstant(tv)) {
                continue;
            }

            vars_of_root.insert(tv);
        }
    }

    /**
     * @brief Returns the size of the unique table.
     * @return The number of nodes in the unique table.
     */
    size_t Manager::uniqueTableSize() {
        return uniqueTable.size();
    }

    /**
     * @brief Prints the contents of the unique table.
     */
    void Manager::printUniqueTable() {
        std::cout << "Unique Table Contents:" << std::endl;
        std::cout << "ID | High | Low | TopVar" << std::endl;
        std::cout << "---|------|-----|--------" << std::endl;
        for (size_t i = 0; i < uniqueTable.size(); ++i) {
            const Node &node = uniqueTable[i];
            std::cout << i << "  |  " << node.high << "   |  " << node.low << "  |  " << node.topVar << std::endl;
        }
    }

    /**
     * @brief Visualizes the BDD and save it to a file.
     * @param filepath The path to the output file.
     * @param root The BDD_ID of the root node.
     */
    void Manager::visualizeBDD(std::string filepath, BDD_ID &root) {
        std::ofstream ofs(filepath);
        if (!ofs.is_open()) {
            std::cerr << "visualizeBDD: cannot open " << filepath << " for writing\n";
            return;
        }

        std::set<BDD_ID> allNodes;
        findNodes(root, allNodes);

        ofs << "digraph ROBDD {\n";
        ofs << "  rankdir=TB;\n";  // Top to bottom layout

        // Draw all nodes
        for (BDD_ID id : allNodes) {
            if (isConstant(id)) {
                // Terminal nodes as boxes
                std::string label = (id == true_id) ? "True" : "False";
                ofs << "  id" << id << " [shape=box, label=\"" << label << "\"];\n";
            } else {
                // Variable nodes as circles
                const Node &n = uniqueTable[id];
                std::string varname = getTopVarName(n.topVar);
                if (varname.empty()) {
                    varname = "v" + std::to_string(n.topVar);
                }
                ofs << "  id" << id << " [shape=circle, label=\"" << varname << "\"];\n";
                
                // Draw edges
                ofs << "  id" << id << " -> id" << n.high << " [style=solid];\n";
                ofs << "  id" << id << " -> id" << n.low << " [style=dashed, color=gray];\n";
            }
        }

        ofs << "}\n";
        ofs.close();
    }

} // namespace ClassProject