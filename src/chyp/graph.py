from typing import List, Set, Dict, Optional, Tuple

class Vertex:
    def __init__(self, v_type: int = 0):
        self.v_type = v_type # number of wires/dimensions usually? No, in chyp it's just a vertex in the hypergraph.
        # In Chyp, vertices represent the wires.
        # Edges represent the generators/operations.

class Edge:
    def __init__(self, label: str, inputs: List[int], outputs: List[int]):
        self.label = label
        self.inputs = inputs   # indices of vertices
        self.outputs = outputs # indices of vertices

class Graph:
    def __init__(self):
        self.vertices: int = 0 # count of vertices
        self.edges: List[Edge] = []
        self.inputs: List[int] = []  # boundary vertices (inputs)
        self.outputs: List[int] = [] # boundary vertices (outputs)

    def add_vertex(self) -> int:
        v = self.vertices
        self.vertices += 1
        return v

    def add_edge(self, label: str, inputs: List[int], outputs: List[int]):
        self.edges.append(Edge(label, inputs, outputs))

    def copy(self):
        g = Graph()
        g.vertices = self.vertices
        g.edges = [Edge(e.label, e.inputs[:], e.outputs[:]) for e in self.edges]
        g.inputs = self.inputs[:]
        g.outputs = self.outputs[:]
        return g

    def tensor(self, other: 'Graph') -> 'Graph':
        # Parallel composition
        g = self.copy()
        offset = g.vertices

        g.vertices += other.vertices

        for e in other.edges:
            new_inputs = [v + offset for v in e.inputs]
            new_outputs = [v + offset for v in e.outputs]
            g.edges.append(Edge(e.label, new_inputs, new_outputs))

        g.inputs.extend([v + offset for v in other.inputs])
        g.outputs.extend([v + offset for v in other.outputs])
        return g

    def compose(self, other: 'Graph') -> 'Graph':
        # Sequential composition: self ; other
        # Outputs of self must match inputs of other
        if len(self.outputs) != len(other.inputs):
            raise ValueError(f"Arity mismatch: {len(self.outputs)} != {len(other.inputs)}")

        # We need to merge the output vertices of self with the input vertices of other
        # Simplest way is to take union of vertices and redirect edges of other

        g = self.copy()
        offset = g.vertices

        # Mapping from other's vertices to g's vertices
        v_map = {}

        # Map inputs of other to outputs of self
        for i, v_other_in in enumerate(other.inputs):
            v_map[v_other_in] = self.outputs[i]

        # Map remaining vertices of other to new vertices in g
        current_new_vertex = g.vertices
        for v in range(other.vertices):
            if v not in v_map:
                v_map[v] = current_new_vertex
                current_new_vertex += 1

        g.vertices = current_new_vertex

        # Add edges from other, using the mapping
        for e in other.edges:
            new_inputs = [v_map[v] for v in e.inputs]
            new_outputs = [v_map[v] for v in e.outputs]
            g.edges.append(Edge(e.label, new_inputs, new_outputs))

        g.outputs = [v_map[v] for v in other.outputs]
        return g

    def __repr__(self):
        return f"Graph(v={self.vertices}, e={len(self.edges)}, in={self.inputs}, out={self.outputs})"

def gen(name: str, dom: int, cod: int) -> Graph:
    g = Graph()
    # Create vertices for inputs
    inputs = [g.add_vertex() for _ in range(dom)]
    # Create vertices for outputs
    outputs = [g.add_vertex() for _ in range(cod)]

    g.inputs = inputs
    g.outputs = outputs

    # Add the generator as an edge
    g.add_edge(name, inputs, outputs)
    return g

def identity(n: int) -> Graph:
    g = Graph()
    wires = [g.add_vertex() for _ in range(n)]
    g.inputs = wires
    g.outputs = wires
    return g

def swap() -> Graph:
    g = Graph()
    v1 = g.add_vertex()
    v2 = g.add_vertex()
    g.inputs = [v1, v2]
    g.outputs = [v2, v1]
    return g

def permute(p: List[int]) -> Graph:
    g = Graph()
    n = len(p)
    wires = [g.add_vertex() for _ in range(n)]
    g.inputs = wires
    g.outputs = [wires[i] for i in p]
    return g
