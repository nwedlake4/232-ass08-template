#ifndef UNITY_H
#define UNITY_H
#include "unity.h"
#endif

#include "code.hpp"
#include <cstdio>
#include <fstream>
#include <string>

// The sample tree used in many tests:  10 (left 5 (left 3, right 7), right 20)
// Build it with setRoot / addLeft / addRight.
// Temporary files: choose a file name, and remove it at the end with std::remove(name).

// ============================================================
// PART 1 Tests: text views
// ============================================================

/// Create an EMPTY BinaryTree.
/// Verify that formatSideways(), formatLevelOrder() and formatDfs() all return "".
void test_format_empty_tree_is_empty_string(void)
{
    BinaryTree tree;
    std::string s = tree.formatSideways(1);
    std::string s2 = tree.formatLevelOrder();
    TEST_ASSERT_TRUE_MESSAGE(s == "", "String not empty");
    TEST_ASSERT_TRUE_MESSAGE(s2 == "", "String not empty");
}

/// A tree with ONLY the root 42.
/// Verify formatSideways() returns "--> 42\n".
void test_format_sideways_single_node(void)
{
    BinaryTree tree;
    tree.setRoot(42);
    std::string s = tree.formatSideways(0);
    TEST_ASSERT_TRUE_MESSAGE(s == "--> 42\n", "string not expected value");
}

/// Build the sample tree.
/// Verify formatLevelOrder() returns "10\n5 20\n3 7\n".
void test_format_level_order_levels(void)
{
    BinaryTree tree;
    tree.setRoot(10);
    TreeNode * x = tree.addLeft(tree.getRoot(), 5);
    TreeNode * y = tree.addRight(tree.getRoot(), 20);
    tree.addLeft(x, 3);
    tree.addRight(y, 7);
    std::string s = tree.formatLevelOrder();
    TEST_ASSERT_TRUE_MESSAGE(s == "10\n5 20\n3 7\n", "string is not expected value");
}

/// Build the sample tree.
/// Verify formatDfs() returns "10 5 3 7 20\n".
void test_format_dfs_preorder(void)
{
    BinaryTree tree;
    tree.setRoot(10);
    TreeNode * x = tree.addLeft(tree.getRoot(), 5);
    TreeNode * y = tree.addRight(tree.getRoot(), 20);
    tree.addLeft(x, 3);
    tree.addRight(x, 7);
    std::string s = tree.formatDfs();
    TEST_ASSERT_TRUE_MESSAGE(s == "10 5 3 7 20\n", "string not expected value");
}

// ============================================================
// PART 2 Tests: binary files
// ============================================================

/// Build the sample tree. save() it to a file, then restore it with BinaryTree loaded(filename).
/// Verify loaded.size() is 5 and loaded.preorder() and loaded.inorder() equal those of the original.
/// Remove the file at the end.
void test_save_and_load_roundtrip(void)
{
    BinaryTree tree;
    tree.setRoot(10);
    TreeNode * x = tree.addLeft(tree.getRoot(), 5);
    TreeNode * y = tree.addRight(tree.getRoot(), 20);
    tree.addLeft(x, 3);
    tree.addRight(x, 7);
    tree.save("file.bin");

    BinaryTree tree2("file.bin");
    std::string s = tree2.formatDfs();
    TEST_ASSERT_TRUE_MESSAGE(tree2.size() == 5, "Tree size not 5");
    TEST_ASSERT_TRUE_MESSAGE(tree2.preorder() == tree.preorder(), "Tree preorders not equal");
    TEST_ASSERT_TRUE_MESSAGE(tree2.inorder() == tree.inorder(), "Tree inorders not equal");

}

/// Save an EMPTY tree and load it back.
/// Verify the loaded tree is empty() and its size() is 0. Remove the file.
void test_save_and_load_empty_tree(void)
{
    BinaryTree tree;
    tree.save("file2.bin");

    BinaryTree tree2("file2.bin");
    
    TEST_ASSERT_TRUE_MESSAGE(tree2.empty(), "tree not empty");
    TEST_ASSERT_TRUE_MESSAGE(tree2.size() == 0, "size not 0");
}

/// Try to construct a BinaryTree from a file that does not exist.
/// Verify that TreeFileError is thrown (use try / catch and a bool flag).
void test_load_missing_file_throws(void)
{
    bool error = false;
    try {
        BinaryTree tree("file3.bin");
    }
    catch (...){
        error = true;
    };
    TEST_ASSERT_TRUE_MESSAGE(error == true, "error not thrown");
}

/// Create a file with std::ofstream (binary) that holds the 4 bytes "XXXX", then a std::int32_t 0
/// and a 0 byte (use write(), not <<). Try to construct a BinaryTree from it.
/// Verify that TreeFileError is thrown. Remove the file.
void test_load_wrong_magic_throws(void)
{
    std::ofstream file4("file4.bin");
    const char * bytes = "XXXX";
    file4.write(bytes, 4);
    int32_t count = 0;
    file4.write(reinterpret_cast<char *>(&count), 4);
    const char byte = 0;
    file4.write(&byte, 1);

    bool error = false;
    try {
        BinaryTree tree("file4.bin");
    }
    catch (...){
        error = true;
    };
    TEST_ASSERT_TRUE_MESSAGE(error == true, "error not thrown");
}
