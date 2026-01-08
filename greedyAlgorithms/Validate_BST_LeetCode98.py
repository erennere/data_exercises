#   Created by Elshad Karimov 
#   Copyright © AppMillers. All rights reserved.

# Validate BST

class TreeNode:
     def __init__(self, value):
         self.val = value
         self.left = None
         self.right = None


def isValidBST(root, low=float('-inf'), high=float('inf')):
     if root is None:
          return True
     if low < root.val < root.high:
          return True
     return (isValidBST(root.left, high=root.val)
     and isValidBST(root.right, low=root.val))