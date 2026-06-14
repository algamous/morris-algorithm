// MorrisTraversalImprovement.cpp

#include <iostream>
#include <assert.h>
#ifdef _DEBUG
#define ASSERT assert
#else
#define ASSERT 
#endif

/* Morris Binary Tree Traversal algorithm.  O(1) space complexity. This algorithm performs in-order
traversal without recursion or an auxiliary stack.

Description:
If current node has left subtree, find the rightmost node of this left subtree. If the binary tree is 
sorted (BST), this rightmost node holds the max value of the left subtree and is the last node 
visited during left-side processing. Therefore, after visiting this rightmost node, the algorithm 
should return to the current node. 
The right child pointer (pR) of this rightmost node is always equal to nullptr. In Morris Traversal, 
this pointer is reused to store a link back to the current node. This replaces the need for a stack.  

By definition, in-order traversal processes the left subtree (*pL), then the current node, and 
finally the right subtree (*pR). Storing a pointer to the current node in the pR field of the 
rightmost node ensures the traversal returns to the current node following the normal logic.

Consequently, each node with a left subtree (pL != nullptr) is visited twice:
1. The first visit initiates left subtree processing.
2. The second visit processes the current node and the right subtree.

To distinguish between these two visits, the algorithm searches for the rightmost node of the left
subtree while comparing its pR pointer against both nullptr and the current node (pNode).
If pR is nullptr: This is the first visit. The nullptr is replaced with a pointer to the current 
node creating a temporary return link.
If pR points to the current node: This is the second visit. The temporary link is replaced with 
nullptr (the original value of this pointer), and processing continues to the current node and 
its right subtree.
*/



struct tNode
{
    tNode* pL;
    tNode* pR;
    int data;
}; 

static inline void processCurrentNode(tNode* pNode)
{
    // process pNode->data ...
}

void MorrisBinaryTreeTraversal(tNode* pNode)
{
    while (pNode)
    {
        if (pNode->pL)
        {
            tNode* pRightmostNode = pNode->pL;
            while (pRightmostNode->pR && pRightmostNode->pR != pNode)
            {
                pRightmostNode = pRightmostNode->pR;
            }

            if (!pRightmostNode->pR)
            {
                // First visit of pNode.
                pRightmostNode->pR = pNode;

                // process left subtree.
                pNode = pNode->pL;
                continue;
            }
            else
            {
                // pRightmostNode->pR == pNode. Second visit of pNode.
                pRightmostNode->pR = nullptr;
            }
        }

        // Process current node.
        processCurrentNode(pNode);

        // Process right subtree or, if pNode is the Rightmost node of a subtree,
        // return to the parent node of this subtree.
        pNode = pNode->pR;
    }
}

/* Improved Morris Algorithm:
This algorithm takes advantage of the fact that the node structure (tNode) is almost always aligned 
on at least a two-byte boundary. This occurs because the structure is typically aligned on the size
of pointer, which is greater than one byte on 16-bit and higher processors.
Consequently, the least significant bit of the tNode::pR pointer is always zero; this bit can be 
reused to distinguish between the original tNode::pR value pointing to a right subtree and a 
temporary value pointing to the parent node during tree traversal. This optimization eliminates the
need for a second search for the rightmost node of the left subtree for every node containing a left
subtree.
*/
typedef unsigned long long ptrSizeUint;
static inline tNode* setLSBit(tNode* p)
{
    static_assert(sizeof(ptrSizeUint) >= 2);
    static_assert(sizeof(void*) == sizeof(ptrSizeUint));
    ASSERT(0 == ((ptrSizeUint)p & 1));
    return (tNode*)((ptrSizeUint)p | 1);
}

static inline tNode* clrLSBit(tNode* p)
{
    return (tNode*)((ptrSizeUint)p & ~(ptrSizeUint)1);
}

static inline bool isLSBit(tNode* p)
{
    return ((ptrSizeUint)p & 1);
}

void MorrisBinaryTreeTraversal_improved(tNode* pNode)
{
    bool bLeftSubtreeDone = false; // Set to true if pNode->pL subtree has already been 
                                   // processed, i.e. second second visit of (*pNode). 
    while (pNode)
    {
        ASSERT(!isLSBit(pNode));

        if (!bLeftSubtreeDone && pNode->pL)
        {
            // First visit of pNode and the left subtree exists.
            // Temporary set pR of the Rightmost node of the left subtree. 
            tNode* pRightmostNode = pNode->pL;
            while (pRightmostNode->pR)
            {
                pRightmostNode = pRightmostNode->pR;
            }

            // pRightmostNode points to the Rightmost node of pNode->pL subtree.
            // Set pR to point to the current node + mark it as such.
            pRightmostNode->pR = setLSBit(pNode);

            // Process left subtree.
            pNode = pNode->pL;
            continue;
        }

        bLeftSubtreeDone = false;

        // Process current node.
        processCurrentNode(pNode);

        // Process right subtree or, if pNode is the Rightmost node of a subtree,
        // return to the parent node of this subtree.
        if (isLSBit(pNode->pR))
        {
            // pNode->pR is a temporary pointer to the root node of the subtree
            tNode* pTmp = clrLSBit(pNode->pR); 
            pNode->pR = nullptr; // Restore original value of pNode->pR.
            pNode = pTmp; // Return to the parent node of this subtree.
            bLeftSubtreeDone = true; // Note the fact that pNode->pL has already been processed.  
        }
        else
        {
            pNode = pNode->pR; // Continue to the right child node
        }
    }
}


// Performance test

#include <chrono>
#include <vector>

tNode* buildTestTree(int start, int end)
{
    if (start > end) return nullptr;
    int mid = start + (end - start) / 2;
    tNode* node = new tNode{ nullptr, nullptr, mid };
    node->pL = buildTestTree(start, mid - 1);
    node->pR = buildTestTree(mid + 1, end);
    return node;
}

long long runBenchmark(void (*traversal)(tNode*), tNode* root, int iterations)
{
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < iterations; ++i)
    {
        traversal(root);
    }

    auto end = std::chrono::high_resolution_clock::now();
    long long elapsed = (end - start).count();

    return elapsed;
}

int main()
{
    std::cout << "--- Performance Test ---" << std::endl;

    struct tResult { long long base; long long test; };

    std::vector<tResult> results;
    results.reserve(100);
    tNode* testTree = buildTestTree(0, 99999999);

    for (int testCnt = 0; testCnt < 10; ++testCnt)
    {
        auto base = runBenchmark(MorrisBinaryTreeTraversal, testTree, 500);
        auto test = runBenchmark(MorrisBinaryTreeTraversal_improved, testTree, 500);
        results.push_back({base,test});
    }

    std::cout << "Test results: \nbasic Morris traversal  vs. improved Morris traversal\n";

    long long baseTotal = 0;
    long long testTotal = 0;

    for (auto res : results)
    {
        std::cout << std::left << std::setw(26) << std::fixed << std::setprecision(4)
            << res.base << " | " << res.test << "  ms. " << "\n";

        baseTotal += res.base;
        testTotal += res.test;
    }

    std::cout << "baseTotal " << baseTotal << " testTotal " << testTotal << "  ms. " << "\n";
    baseTotal *= 100;
    std::cout << "improvement " << baseTotal/testTotal - 100 << "%\n";

    return 0;
}

/*
Test results:
basic Morris traversal  vs. improved Morris traversal
460562105400               | 378829885200  ms.
431948362000               | 376444056600  ms.
456690018100               | 376689780300  ms.
462843494600               | 384083717100  ms.
464689520000               | 386053104300  ms.
469874225000               | 388273959300  ms.
465118989400               | 390743107500  ms.
466998558900               | 385988686500  ms.
461287150800               | 399934390500  ms.
473611486100               | 392182433800  ms.
baseTotal 4613623910300 testTotal 3859223121100  ms.
improvement 19%


Disclaimer:
On my machine, the tests above showed a 19% performance improvement, but your mileage may
vary. As with any performance optimization, the only reliable way to determine whether
a particular change yields a meaningful improvement, has no measurable effect, or causes
performance degradation is to measure performance with and without the change on a production
system using real-world data.
The results will likely depend on the amount of available physical memory (whether the tree 
is resident in memory or paged out by the operating system), whether the tree is balanced, 
and many other factors.
*/


