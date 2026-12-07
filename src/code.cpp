// ============================================================
// CSCI 232 Assignment 08 – Binary Tree: Text Views and Binary Files
// Student Implementation
// ============================================================

#include "code.hpp"
#include <format>
#include <queue>
#include <stack>

// Uncomment the author block below and fill in your name:

std::string AUTHOR_NAME       = "Nolan Wedlake";
std::string AUTHOR_AUTHORSHIP = "I acknowledge that I have worked on this "
"assignment independently, except where explicitly noted and referenced. "
"Any collaboration or use of external resources has been properly cited. "
"I am fully aware of the consequences of academic dishonesty and agree "
"to abide by the university's academic integrity policy.";

// ===== BEGIN PART 1 (do not remove this marker) =====
// ============================================================
// PART 1: Text views of the tree
// ============================================================
// Return std::string, never print. Build text with std::format, std::to_string and +=.

/// Public entry point: check indent, create the result string, call sidewaysFrom.
/// Throws std::invalid_argument if indent is negative.
std::string BinaryTree::formatSideways(int indent) const
{
    std::string x = "";
    if (indent < 0) {
        throw std::invalid_argument("Indent less than 0");
    }
    sidewaysFrom(rootPtr, 0, indent, x);
    return x;
}

/// Recursive helper: right subtree first, then the node, then the left subtree.
/// A node at depth 'depth' is printed as  (depth * indent spaces) + "--> " + value + "\n".
void BinaryTree::sidewaysFrom(const TreeNode *node, int depth, int indent, std::string &out)
{
    if (node == nullptr) {
        return;
    }
    if (node->getRight() != nullptr) {
        sidewaysFrom(node->getRight(), depth+1, indent, out);
    }
    for (int i = 0; i < depth * indent; i++) {
        out += " ";
    }
    out += "--> " + std::to_string(node->getValue()) + "\n";
    if (node->getLeft() != nullptr) {
        sidewaysFrom(node->getLeft(), depth+1, indent, out);
    }
}

/// One line per level, values separated by ONE space. Use std::queue<const TreeNode *>.
/// Hint: at the start of every level, q.size() is the number of nodes on that level.
/// Skeleton:  push the root; while the queue is not empty: levelSize = q.size();
///            repeat levelSize times: take the front, pop it, append its value to the line,
///            push its left and right child (when they exist); then append the line and '\n'.
std::string BinaryTree::formatLevelOrder() const
{
    std::string string = "";
    std::queue<const TreeNode *> x;
    if (rootPtr == nullptr) {
        return string;
    }
    x.push(rootPtr);
    while (x.empty() != true) {
        int size = x.size();
        for (int i = 0; i < size; i++) {
            const TreeNode * node = x.front();
            x.pop();
            string += std::to_string(node->getValue()) + (i < size - 1 ? " " : "");
            if (node->getLeft() != nullptr) {
            x.push(node->getLeft());
            }
            if (node->getRight() != nullptr) {
            x.push(node->getRight());
            }
        }
        string += "\n";
        
    }
    return string;
}

/// Preorder in ONE line, values separated by ONE space. Use std::stack<const TreeNode *>.
/// Skeleton: the same loop as the level order, with a stack: take the top, pop it, append its
/// value, push the RIGHT child, then push the LEFT child (LIFO: the left one comes out first).
std::string BinaryTree::formatDfs() const
{
    std::string string = "";
    std::stack<const TreeNode *> x;
    if (rootPtr == nullptr) {
        return string;
    }
    x.push(rootPtr);
    while (x.empty() != true) {
        int size = x.size();
        for (int i = 0; i < size; i++) {
            const TreeNode * node = x.top();
            x.pop();
            string += std::to_string(node->getValue());
            if (node->getRight() != nullptr) {
            x.push(node->getRight());
            }
            if (node->getLeft() != nullptr) {
            x.push(node->getLeft());
            }
            string += (!x.empty() ? " " : "");
        }
        
    }
    string += "\n";
    return string;
    //return "";
}
// ===== END PART 1 (do not remove this marker) =====

// ===== BEGIN PART 2 (do not remove this marker) =====
// ============================================================
// PART 2: Binary serialization (write / read, no << and no >>)
// ============================================================

/// Writes ONE position: a 0 byte for a missing child, or a 1 byte + the value (std::int32_t)
/// + the left subtree + the right subtree. Recursive, preorder.
void BinaryTree::writeNode(const TreeNode *node, std::ofstream &out)
{
    if (node == nullptr) {
        const char marker = 0;
        out.write(&marker, sizeof(marker));
        return;
    }

    const char marker = 1;
    out.write(&marker, sizeof(marker));

    const std::int32_t value = static_cast<std::int32_t>(node->getValue());
    out.write(reinterpret_cast<const char *>(&value), sizeof(value));

    writeNode(node->getLeft(), out);
    writeNode(node->getRight(), out);
}

/// Opens the file (std::ios::binary), writes kMagic, the count as std::int32_t, then the body.
/// Throws TreeFileError if the file cannot be opened or if writing fails (flush, then check the stream).
void BinaryTree::save(const std::string &filename) const
{
    std::ofstream out(filename, std::ios::binary | std::ios::trunc);
    if (!out) {
        throw TreeFileError("Could not open file '" + filename + "' for writing");
    }

    out.write(kMagic, sizeof(kMagic));

    const std::int32_t nodeCount = static_cast<std::int32_t>(count);
    out.write(reinterpret_cast<const char *>(&nodeCount), sizeof(nodeCount));

    writeNode(rootPtr, out);

    out.flush();
    if (!out) {
        throw TreeFileError("Could not write file '" + filename + "'");
    }
}

/// Reads ONE position into 'slot'. Check the stream after EVERY read. Reject a marker that is
/// neither 0 nor 1 and a body with more nodes than announced. Link the new node into the tree
/// (slot = node) BEFORE reading its children, and set its parentPtr.
void BinaryTree::readNode(std::ifstream &in, TreeNode *parentPtr, TreeNode *&slot,
                          std::int32_t &nodesRead, std::int32_t expectedCount)
{
    char marker = 0;
    in.read(&marker, sizeof(marker));
    if (!in){
        throw TreeFileError("Cannot read in");
    }
    if (marker == 0){
        slot = nullptr;
        return;
    }
    if (marker != 1){
        throw TreeFileError("Invalid marker");
    }
    if (nodesRead >= expectedCount) {
        throw TreeFileError("More nodes read than expected");
    }
    std::int32_t x = 0;
    in.read(reinterpret_cast<char *>(&x), sizeof(x));
    if (!in){
        throw TreeFileError("Could not read value");
    }
    TreeNode * n = new TreeNode(x);
    n->parentPtr = parentPtr;
    slot = n;

    nodesRead++;

    readNode(in, n, n->leftPtr, nodesRead, expectedCount);
    readNode(in, n, n->rightPtr, nodesRead, expectedCount);
}

/// Restoring constructor. Open the file, check the magic and the count, read the body with
/// readNode, check that nodesRead equals the announced count. Any problem: throw TreeFileError.
/// A half-built tree must be destroyed (try / catch (...) { destroy(newRoot); throw; }).
BinaryTree::BinaryTree(const std::string &filename) : rootPtr(nullptr), count(0)
{
    // TODO: implemen
    std::ifstream in(filename, std::ios::binary);
    if (!in){
        throw TreeFileError("Could not open file: " + filename);
    }
    char header [sizeof(kMagic)];
    in.read(header, sizeof(kMagic));
    for (int i = 0; i <sizeof(kMagic); i++) {
        if (header[i] != kMagic[i]) {
            throw TreeFileError("Header does not match kMagic");
        }
    }
    int32_t x = 0;
    in.read(reinterpret_cast<char *>(&x), sizeof(x));
    if (!in){
        throw TreeFileError("File ended early");
    }
    if (x < 0 || x > kMaxNodes) {
        throw TreeFileError("Tree not right");
    }
    TreeNode * root = nullptr;
    int32_t count = 0;
    try {
        readNode(in, nullptr, root, count, x);
        if (count != x){
            throw TreeFileError("Tree doesn't have expected number of nodes");
        }
    }
    catch(...) {
        destroy(root);
        throw TreeFileError("Failed to build tree");
    }
    rootPtr = root;
    this->count = count;

}
// ===== END PART 2 (do not remove this marker) =====
