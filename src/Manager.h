#ifndef VDSPROJECT_MANAGER_H
#define VDSPROJECT_MANAGER_H

#include "ManagerInterface.h"
#include <string>
#include <set>
#include <vector>
#include <unordered_map>

namespace ClassProject {

    class Manager : public ManagerInterface {
        
    private:
        BDD_ID true_id = 1;
        BDD_ID false_id = 0;

        struct Node {
            BDD_ID high;
            BDD_ID low;
            BDD_ID topVar;
        };
        std::vector<Node> uniqueTable;
        std::unordered_map<std::string, BDD_ID> labelMap;
        
        // Computed table: cache for ite(f, g, h) results
        // Key format: "ite:f:g:h"
        std::unordered_map<std::string, BDD_ID> computedTable;

        // Helper to create canonical key for computed table
        inline std::string makeComputedKey(BDD_ID f, BDD_ID g, BDD_ID h) const {
            return "ite:" + std::to_string(f) + ":" + std::to_string(g) + ":" + std::to_string(h);
        }
    
    public:
        Manager() {
            // create False node at ID 0
            uniqueTable.push_back(Node{0, 0, 0});

            // create True node at ID 1
            uniqueTable.push_back(Node{1, 1, 1});
        }

        // Clear computed table between independent BDD constructions (optional)
        void clearComputedTable() {
            computedTable.clear();
        }

        void insert(std::set<BDD_node> node);
        
        BDD_ID createVar(const std::string &label) override;

        const BDD_ID &True() override;
        const BDD_ID &False() override;

        bool isConstant(BDD_ID f) override;
        bool isVariable(BDD_ID x) override;

        BDD_ID topVar(BDD_ID f) override;

        BDD_ID ite(BDD_ID i, BDD_ID t, BDD_ID e) override;

        BDD_ID coFactorTrue(BDD_ID f, BDD_ID x) override;
        BDD_ID coFactorFalse(BDD_ID f, BDD_ID x) override;
        BDD_ID coFactorTrue(BDD_ID f) override;
        BDD_ID coFactorFalse(BDD_ID f) override;

        BDD_ID findOrCreateNode(BDD_ID topVar, BDD_ID low, BDD_ID high);

        BDD_ID and2(BDD_ID a, BDD_ID b) override;
        BDD_ID or2(BDD_ID a, BDD_ID b) override;
        BDD_ID xor2(BDD_ID a, BDD_ID b) override;
        BDD_ID neg(BDD_ID a) override;
        BDD_ID nand2(BDD_ID a, BDD_ID b) override;
        BDD_ID nor2(BDD_ID a, BDD_ID b) override;
        BDD_ID xnor2(BDD_ID a, BDD_ID b) override;

        std::string getTopVarName(const BDD_ID &root) override;

        void findNodes(const BDD_ID &root, std::set<BDD_ID> &nodes_of_root) override;
        void findVars(const BDD_ID &root, std::set<BDD_ID> &vars_of_root) override;

        size_t uniqueTableSize() override;

        void printUniqueTable();
        void visualizeBDD(std::string filepath, BDD_ID &root) override;
    };

} // namespace ClassProject

#endif