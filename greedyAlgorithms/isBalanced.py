#   Created by Elshad Karimov 
#   Copyright © AppMillers. All rights reserved.

# Balanced Tree

class Node():
    def __init__(self, value, left=None, right=None):
        self.value = value
        self.left = left
        self.right = right

def checkHeight(root):
    if root is None:
        return 0

    left = checkHeight(root.left)
    if left == -1:
        return -1

    right = checkHeight(root.right)
    if right == -1:
        return -1

    if abs(left - right) > 1:
        return -1

    return 1 + max(left, right)

def isBalanced(root):
    return checkHeight(root) != -1

a1 = Node(1)
a2 = Node(2)
a3 = Node(3)
a4 = Node(4)
a5 = Node(5)
a6 = Node(6)
a7 = Node(7)

a2.left = a4
a2.right = a5
a6.left = a7
a3.left = a6
a1.left = a2
a1.right = a3
print(isBalanced(a1))






