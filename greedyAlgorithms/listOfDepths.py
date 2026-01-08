#   Created by Elshad Karimov 
#   Copyright © AppMillers. All rights reserved.

# List of Depth
#Given a binary search tree, 
# design an algorithm which creates 
# a linked list of all the nodes at each depth
#  (ie , if you have a tree with depth D, you’ll have D linked lists)

from collections import deque
class LinkedList:
    def __init__(self, val):
        self.val = val
        self.next = None
    
    def add(self, val):
        if self.next == None:
            self.next = LinkedList(val)
        else:
            self.next.add(val)
    def __str__(self):
        return "({val})".format(val = self.val) + str(self.next)

class BinaryTree:
    def __init__(self, val):
        self.val = val
        self.left = None
        self.right = None
    
def treeToLinkedList(root):
    if not root:
        return {}

    levels = {}          # depth → LinkedList
    queue = deque()
    queue.append((root, 0))

    while queue:
        node, depth = queue.popleft()

        if depth not in levels:
            levels[depth] = LinkedList(node.val)
        else:
            levels[depth].add(node.val)

        if node.left:
            queue.append((node.left, depth + 1))
        if node.right:
            queue.append((node.right, depth + 1))

    return levels

