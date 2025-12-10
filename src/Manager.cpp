#include "Manager.h"
#include <iostream>
#include <algorithm>

namespace robdd {

    void Manager::insert(std::set<BDD_node> node){
        return;
    }

    BDD_ID Manager::createVar(const std::string &label) {
        // Check if variable already exists
        if (labelMap.find(label) != labelMap.end()) {
            return labelMap[label];   
        }

        BDD_ID id = uniqueTable.size();
        uniqueTable.push_back(Node{true_id, false_id, id});
        labelMap[label] = id;
        ++next_variable_id;
        return id;
    }

    // Returns the ID representing terminal case True (1)
    const BDD_ID &Manager::True() {
        return true_id;
    }

    // Returns the ID representing terminal case False (0)
    const BDD_ID &Manager::False() {
        return false_id;
    }

    // Checks whether the given ID is terminal case
    bool Manager::isConstant(BDD_ID f) {
        if (f == true_id || f == false_id)
            return true;
        else
            return false;
    }

    // Checks if the given ID is variable node (???)
    bool Manager::isVariable(BDD_ID x) {
        if((x >= 2) && (x < next_variable_id)) {
            return true;   
        }
        else {
            return false;
        }
    }

    // Returns the ID of the top variable of the given node (???)
    BDD_ID Manager::topVar(BDD_ID f) {
        return uniqueTable[f].topVar;
    }

    /// Implements the ite algorithm
    BDD_ID Manager::ite(BDD_ID i, BDD_ID t, BDD_ID e) {
        // Check for terminal cases
        if (i == true_id) {
            return t;
        }
        if (i == false_id) {
            return e;
        }
        if (t == e) {
            return t;
        }
        if (t == true_id && e == false_id) {
            return i;
        }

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
            return low;
        }

        // Uniqueness check 
        return findOrCreateNode(v, low, high);
    }

    BDD_ID Manager::coFactorTrue(BDD_ID f, BDD_ID x) {
        if (isConstant(f)) 
            return f;

        // Get the top variable of f
        const Node& node = uniqueTable[f];
        BDD_ID v = node.topVar;  

        // Already at the top of this node
        if (x == v) 
            return node.high;
        // x doesn't appear in f
        if (x < v) 
            return f;
        
        // x > v, need to go deeper
        BDD_ID low_cf  = coFactorTrue(node.low,  x);
        BDD_ID high_cf = coFactorTrue(node.high, x);

        // If both branches lead to same result
        if (low_cf == high_cf)
            return low_cf;

        // Build new node with cofactored branches
        return ite(v, high_cf, low_cf);
    }

    BDD_ID Manager::coFactorFalse(BDD_ID f, BDD_ID x) {
        if (isConstant(f)) 
            return f;

        const Node& node = uniqueTable[f];
        BDD_ID v = node.topVar;  

        if (x == v) 
            return node.low;
        if (x < v) 
            return f;

        BDD_ID low_cf  = coFactorFalse(node.low,  x);
        BDD_ID high_cf = coFactorFalse(node.high, x);

        if (low_cf == high_cf)
            return low_cf;

        return ite(v, high_cf, low_cf);
    }

    BDD_ID Manager::coFactorTrue(BDD_ID f) {
        if (isConstant(f))
            return f;

        const Node& node = uniqueTable[f];
        return node.high;
    }

    BDD_ID Manager::coFactorFalse(BDD_ID f) {
        if (isConstant(f))
            return f;

        const Node& node = uniqueTable[f];
        return node.low;
    }

    BDD_ID Manager::findOrCreateNode(BDD_ID topVar, BDD_ID low, BDD_ID high) {
        // Go through nodes in the table, check if a node with these exact properties already exists
        for (BDD_ID id = 0; id < uniqueTable.size(); ++id) {
            const Node& n = uniqueTable[id];
            if (n.topVar == topVar && n.low == low && n.high == high) {
                return id; 
            }
        }
    
        // If no match found, create a new node and add it to the table
        BDD_ID id = uniqueTable.size();
        uniqueTable.push_back(Node{high, low, topVar});
        return id;
}

    BDD_ID Manager::and2(BDD_ID a, BDD_ID b) {
        return ite(a, b, false_id);
    }

    BDD_ID Manager::or2(BDD_ID a, BDD_ID b) {
        return ite(a, true_id, b);
    }

    BDD_ID Manager::xor2(BDD_ID a, BDD_ID b) {
        return ite(a, neg(b), b);
    }

    BDD_ID Manager::neg(BDD_ID a) {
        return ite(a, false_id, true_id);
    }

    BDD_ID Manager::nand2(BDD_ID a, BDD_ID b) {
        return ite(a, neg(b), true_id);
    }

    BDD_ID Manager::nor2(BDD_ID a, BDD_ID b) {
        return ite(a, false_id, neg(b));
    }

    BDD_ID Manager::xnor2(BDD_ID a, BDD_ID b) {
        return ite(a, b, neg(b));
    }

    std::string Manager::getTopVarName(const BDD_ID &root) {
        (void)root;
        return std::string();
    }

    void Manager::findNodes(const BDD_ID &root, std::set<BDD_ID> &nodes_of_root) {
        (void)root; (void)nodes_of_root;
    }

    void Manager::findVars(const BDD_ID &root, std::set<BDD_ID> &vars_of_root) {
        (void)root; (void)vars_of_root;
    }

    size_t Manager::uniqueTableSize() {
        return uniqueTable.size();
    }

    void Manager::printUniqueTable() {
        std::cout << "Unique Table Contents:" << std::endl;
        std::cout << "ID | High | Low | TopVar" << std::endl;
        std::cout << "---|------|-----|--------" << std::endl;
        for (size_t i = 0; i < uniqueTable.size(); ++i) {
            const Node &node = uniqueTable[i];
            std::cout << i << "  |  " << node.high << "   |  " << node.low << "  |  " << node.topVar << std::endl;
        }
    }

    void Manager::visualizeBDD(std::string filepath, BDD_ID &root) {
        (void)filepath; (void)root;
    }

} // namespace robdd
