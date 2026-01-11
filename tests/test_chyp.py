import unittest
from src.chyp.graph import Graph, gen, identity, swap
from src.chyp.parser import Parser

class TestGraph(unittest.TestCase):
    def test_gen(self):
        g = gen("f", 2, 1)
        self.assertEqual(g.vertices, 3) # 2 inputs + 1 output
        self.assertEqual(len(g.inputs), 2)
        self.assertEqual(len(g.outputs), 1)
        self.assertEqual(len(g.edges), 1)

    def test_tensor(self):
        g1 = gen("f", 1, 1)
        g2 = gen("g", 1, 1)
        g = g1.tensor(g2)
        self.assertEqual(g.vertices, 4) # 2 for f, 2 for g
        self.assertEqual(len(g.edges), 2)
        self.assertEqual(len(g.inputs), 2)

    def test_compose(self):
        g1 = gen("f", 1, 1)
        g2 = gen("g", 1, 1)
        # f ; g
        g = g1.compose(g2)
        # f has 1 in (0), 1 out (1)
        # g has 1 in (0->1), 1 out (1->2)
        # Merged vertex 1
        # Total vertices: 0, 1, 2 = 3
        self.assertEqual(g.vertices, 3)
        self.assertEqual(len(g.edges), 2)
        self.assertEqual(len(g.inputs), 1)
        self.assertEqual(len(g.outputs), 1)

class TestParser(unittest.TestCase):
    def test_parser(self):
        p = Parser()
        p.parse("gen f : 2 -> 1")
        self.assertIn("f", p.context.generators)
        self.assertEqual(p.context.generators["f"].dom, 2)

        p.parse("gen g : 1 -> 2")
        p.parse("let a = (g * g) ; (f * f)")
        self.assertIn("a", p.context.vars)

if __name__ == '__main__':
    unittest.main()
