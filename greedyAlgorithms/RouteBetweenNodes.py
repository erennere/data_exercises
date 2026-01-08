#   Created by Elshad Karimov 
#   Copyright © 2021 AppMillers. All rights reserved.

#Route Between Nodes
#Given a directed graph and two nodes (S and E), design an algorithm to find out whether there is a route from S to E.
#Examples

#customDict = { "a" : ["c","d", "b"],
#            "b" : ["j"],
#            "c" : ["g"],
#            "d" : [],
#            "e" : ["f", "a"],
#            "f" : ["i"],
#            "g" : ["d", "h"],
#            "h" : [],
#            "i" : [],
#            "j" : []
#               }
#g = Graph(customDict)
#g.checkRoute("a", "j") #True

class Graph:
    def __init__(self, gdict=None):
        if gdict is None:
            gdict = {}
        self.gdict = gdict
    
    def addEdge(self, vertex, edge):
        self.gdict[vertex].append(edge)
    
    # simple BFS. DFS would be possible as well. 
    def checkRoute(self, startNode, endNode):
        from collections import deque
        dq = deque([startNode])
        while dq:
            current_node = dq.popleft()
            if current_node == endNode:
                return True
            for nxt in self.gdict[current_node]:
                dq.append(nxt)
        return False

