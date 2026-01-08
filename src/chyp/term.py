from typing import Dict, List, Optional
from .graph import Graph, gen, identity, swap, permute

class Term:
    # Base class for terms in the syntax
    def __repr__(self):
        return self.__class__.__name__

class Generator(Term):
    def __init__(self, name: str, dom: int, cod: int):
        self.name = name
        self.dom = dom
        self.cod = cod

    def to_graph(self) -> Graph:
        return gen(self.name, self.dom, self.cod)

    def __repr__(self):
        return self.name

class Identity(Term):
    def __init__(self, n: int = 1):
        self.n = n

    def to_graph(self) -> Graph:
        return identity(self.n)

    def __repr__(self):
        return "id" if self.n == 1 else f"id_{self.n}"

class Swap(Term):
    def __init__(self):
        pass

    def to_graph(self) -> Graph:
        return swap()

    def __repr__(self):
        return "sw"

class Permutation(Term):
    def __init__(self, p: List[int]):
        self.p = p

    def to_graph(self) -> Graph:
        return permute(self.p)

    def __repr__(self):
        return f"sw{self.p}"

class Sequential(Term):
    def __init__(self, t1: Term, t2: Term):
        self.t1 = t1
        self.t2 = t2

    def to_graph(self) -> Graph:
        g1 = self.t1.to_graph()
        g2 = self.t2.to_graph()
        return g1.compose(g2)

    def __repr__(self):
        return f"({self.t1} ; {self.t2})"

class Parallel(Term):
    def __init__(self, t1: Term, t2: Term):
        self.t1 = t1
        self.t2 = t2

    def to_graph(self) -> Graph:
        g1 = self.t1.to_graph()
        g2 = self.t2.to_graph()
        return g1.tensor(g2)

    def __repr__(self):
        return f"({self.t1} * {self.t2})"

class Rule:
    def __init__(self, name: str, lhs: Term, rhs: Term):
        self.name = name
        self.lhs = lhs
        self.rhs = rhs

    def __repr__(self):
        return f"{self.name} : {self.lhs} = {self.rhs}"

class Context:
    def __init__(self):
        self.generators: Dict[str, Generator] = {}
        self.rules: Dict[str, Rule] = {}
        self.vars: Dict[str, Term] = {}

    def add_generator(self, name: str, dom: int, cod: int):
        self.generators[name] = Generator(name, dom, cod)

    def add_rule(self, name: str, lhs: Term, rhs: Term):
        self.rules[name] = Rule(name, lhs, rhs)

    def add_let(self, name: str, term: Term):
        self.vars[name] = term
