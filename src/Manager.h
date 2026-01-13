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

            bool operator==(const Node& other) const {
                return topVar == other.topVar &&
                       low == other.low &&
                       high == other.high;
            }

        };

        struct iteTuple {
            BDD_ID a;
            BDD_ID b; 
            BDD_ID c;
            
            bool operator==(const iteTuple& o) const {
                return a == o.a && b == o.b && c == o.c;
            }
        };

        struct NodeHash {
            std::size_t operator()(const Node& k) const noexcept {
                std::size_t h1 = std::hash<size_t>{}(k.topVar);
                std::size_t h2 = std::hash<size_t>{}(k.low);
                std::size_t h3 = std::hash<size_t>{}(k.high);
        
                // Combine hashes
                std::size_t seed = h1;
                seed ^= h2 + 0x9e3779b9 + (seed << 6) + (seed >> 2);
                seed ^= h3 + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        
                return seed;
            }
        };

        struct iteHash {
            std::size_t operator()(const iteTuple& k) const noexcept {
                std::size_t h1 = std::hash<BDD_ID>{}(k.a);
                std::size_t h2 = std::hash<BDD_ID>{}(k.b);
                std::size_t h3 = std::hash<BDD_ID>{}(k.c);
                std::size_t seed = h1;
                seed ^= h2 + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
                seed ^= h3 + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
                return seed;
            }
        };
        /**
         * 
         * Intention: Change containers to something akin to 
         * unordered_map<BDD_ID, Node>. BDD_ID ideally would be a hash
         * from topVar, low, high. Any other way to ensure uniqueness?
         * This implies a change anywhere the uniqueTable is accessed.
         * 
         * Proposal: BDD_ID = "topvar:low:high".toint()
         */

         // std::vector<Node> uniqueTable;
        std::unordered_map<BDD_ID, Node> uniqueTable;
        std::unordered_map<Node, BDD_ID, NodeHash> reverseUniqueTable;
        std::unordered_map<std::string, BDD_ID> labelTable;
        //If the user createstwo nodes with the same string, its his problem

        // Computed table: cache for ite(f, g, h) results
        std::unordered_map<iteTuple, BDD_ID, iteHash> computedTable;
    
    public:
        Manager() {
            // create False node at ID 0
            uniqueTable.insert({{0, Node{0, 0, 0}},
                               {1, Node{1, 1, 1}}});
            reverseUniqueTable.insert({Node{0, 0, 0}, 0});
            reverseUniqueTable.insert({Node{1, 1, 1}, 1});
            labelTable.insert({"False", 0});
            labelTable.insert({"True", 1});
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