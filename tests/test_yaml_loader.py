import unittest
import yaml
from src.chyp.loader import YAMLLoader

class TestYAMLLoader(unittest.TestCase):
    def test_load_generators(self):
        yaml_content = """
generators:
  f: { dom: 2, cod: 1 }
  g: { dom: 1, cod: 2 }
"""
        loader = YAMLLoader()
        ctx = loader.load(yaml_content)
        self.assertIn('f', ctx.generators)
        self.assertEqual(ctx.generators['f'].dom, 2)
        self.assertEqual(ctx.generators['g'].cod, 2)

    def test_load_let(self):
        yaml_content = """
generators:
  g: { dom: 1, cod: 1 }
let:
  comp: "g ; g"
"""
        loader = YAMLLoader()
        ctx = loader.load(yaml_content)
        self.assertIn('comp', ctx.vars)
        # Verify structure roughly (it's a Sequential)
        self.assertEqual(type(ctx.vars['comp']).__name__, 'Sequential')

    def test_load_rules(self):
        yaml_content = """
generators:
  m: { dom: 2, cod: 1 }
rules:
  assoc:
    lhs: "m * id ; m"
    rhs: "id * m ; m"
"""
        loader = YAMLLoader()
        ctx = loader.load(yaml_content)
        self.assertIn('assoc', ctx.rules)
        self.assertEqual(ctx.rules['assoc'].lhs.__class__.__name__, 'Sequential')

if __name__ == '__main__':
    unittest.main()
