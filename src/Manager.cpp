#include "Manager.h"
#include <iostream>
#include <limits>
#include <algorithm>

namespace robdd {

    void Manager::insert(std::set<BDD_node> node){
        return;
    }

    BDD_ID Manager::createVar(const std::string &label) {
        BDD_ID new_id = uniqueTable.size();

        if (labelMap.find(label) != labelMap.end()) {
            return labelMap[label];   
        }
        else {
            uniqueTable.push_back(Node{true_id, false_id, new_id});
            labelMap[label] = new_id;
            return new_id;
        }
    }

    const BDD_ID &Manager::True() {
        return true_id;
    }

    const BDD_ID &Manager::False() {
        return false_id;
    }

    bool Manager::isConstant(BDD_ID f) {
        if (f == true_id || f == false_id)
            return true;
        else
            return false;
    }

    bool Manager::isVariable(BDD_ID x) {
        if(x != true_id && x != false_id) 
            return true;   
        else
            return false;
    }

    BDD_ID Manager::topVar(BDD_ID f) {
        return uniqueTable[f].topVar;
    }

    /* Needs to be implemented */
    BDD_ID Manager::ite(BDD_ID i, BDD_ID t, BDD_ID e) {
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
        if (t == false_id && e == true_id) {
            return neg(i);  
        }

        BDD_ID vi = isConstant(i) ? std::numeric_limits<BDD_ID>::max() : topVar(i);
        BDD_ID vt = isConstant(t) ? std::numeric_limits<BDD_ID>::max() : topVar(t);
        BDD_ID ve = isConstant(e) ? std::numeric_limits<BDD_ID>::max() : topVar(e);

        BDD_ID v = std::min({vi, vt, ve});  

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

        return findOrCreateNode(v, low, high);
    }

    BDD_ID Manager::coFactorTrue(BDD_ID f, BDD_ID x) {
        if (isConstant(f)) 
        return f;

        const Node& node = uniqueTable[f];
        BDD_ID v = node.topVar;  

        if (x == v) 
            return node.high;
        if (x < v) 
            return f;
        
        BDD_ID low_cf  = coFactorTrue(node.low,  x);
        BDD_ID high_cf = coFactorTrue(node.high, x);

        if (low_cf == high_cf)
            return low_cf;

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
        for (BDD_ID id = 0; id < uniqueTable.size(); ++id) {
            const Node& n = uniqueTable[id];
            if (n.topVar == topVar && n.low == low && n.high == high) {
                return id; 
            }
        }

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
        return ite(a, 0, 1);
    }

    BDD_ID Manager::nand2(BDD_ID a, BDD_ID b) {
        return ite(a, neg(b), 1);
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
