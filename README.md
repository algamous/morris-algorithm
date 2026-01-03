# Improved Version of Morris Binary Tree Traversal  
This project implements an improvement to the Morris Binary Tree Traversal algorithm.

# Overview
The improved algorithm takes advantage of the fact that tree node structures are almost always aligned on at least a two-byte boundary. This occurs because such structures are typically aligned on the size of a pointer, which is greater than one byte on 16-bit and higher processors.
Because of this alignment, the least significant bit of pointers to nodes is always zero. This bit can be used to improve the performance of the traversal algorithm.

# Implementation
MorrisTraversalImprovement.cpp includes:
- The standard Morris Binary Tree Traversal algorithm  
- The improved version leveraging pointer alignment  
- A unit test comparing the performance of both approaches  
See the comments for the MorrisBinaryTreeTraversal() and MorrisBinaryTreeTraversal_improved() functions for detailed explanations.

# Disclaimer
On my machine, the unit test showed a 19% performance improvement, but your mileage may vary. As with any performance optimization, the only reliable way to determine whether a particular change yields a meaningful improvement, has no measurable effect, or causes performance degradation is to measure performance with and without the change on a production system using real-world data. Results may depend on the amount of available physical memory (whether the tree is resident in memory or paged out by the operating system), whether the tree is balanced, and many other factors.
