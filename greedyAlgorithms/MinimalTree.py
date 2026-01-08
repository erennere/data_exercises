#   Created by Elshad Karimov 
#   Copyright © AppMillers. All rights reserved.

# Minimal Binary Search Tree

#Given a sorted (increasing order) array with unique integer elements, write an algorithm to create a binary search tree with minimal height.

#Example

#sortedArray = [1,2,3,4,5,6,7,8,9]
#minimalTree(sortedArray)
 
#Output
 
#   _5__  
#  /    \ 
#  3    8 
# / \  / \
# 2 4  7 9
#/    /   
#1    6 

from collections import deque
from math import ceil
class BSTNode:
    def __init__(self, data=None, left = None, right= None):
        self.data = data
        self.left = left
        self.right = right

def minimalTree(sortedArray):
    n = len(sortedArray)
    queue = deque()
    mid = ceil((n - 1)/2)
    root = BSTNode(sortedArray[mid])
    queue.append((0, mid - 1, root, 'left'))
    queue.append((mid + 1, n - 1, root, 'right'))

    while queue:
        left, right, parent, side = queue.popleft()
        if left > right:
            continue

        mid = ceil((left + right) / 2)
        node = BSTNode(sortedArray[mid])

        if side == 'left':
            parent.left = node
        else:
            parent.right = node

        queue.append((left, mid - 1, node, 'left'))
        queue.append((mid + 1, right, node, 'right'))

    return root

sortedArray = [1,2,3,4,5,6,7,8,9]
root = minimalTree(sortedArray)
def print_tree(tree):
    dq = deque([tree])
    while dq:
        node = dq.popleft()
        print(node.data)
        if node.left:
            dq.append(node.left)
        if node.right:
            dq.append(node.right)
print_tree(root)


