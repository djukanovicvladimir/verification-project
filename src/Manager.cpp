#include "Manager.h"
#include <iostream>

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
        BDD_ID result = 0;
        result = (i && t) || (!i && e);
        return result;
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

    BDD_ID Manager::and2(BDD_ID a, BDD_ID b) {
        (void)a; (void)b;
        return 0;
    }

    BDD_ID Manager::or2(BDD_ID a, BDD_ID b) {
        (void)a; (void)b;
        return 0;
    }

    BDD_ID Manager::xor2(BDD_ID a, BDD_ID b) {
        (void)a; (void)b;
        return 0;
    }

    BDD_ID Manager::neg(BDD_ID a) {
        (void)a;
        return 0;
    }

    BDD_ID Manager::nand2(BDD_ID a, BDD_ID b) {
        (void)a; (void)b;
        return 0;
    }

    BDD_ID Manager::nor2(BDD_ID a, BDD_ID b) {
        (void)a; (void)b;
        return 0;
    }

    BDD_ID Manager::xnor2(BDD_ID a, BDD_ID b) {
        (void)a; (void)b;
        return 0;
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
