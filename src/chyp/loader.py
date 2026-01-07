import yaml
from .parser import Parser
from .term import Context

class YAMLLoader:
    def __init__(self):
        self.parser = Parser()

    def load(self, yaml_content: str) -> Context:
        try:
            data = yaml.safe_load(yaml_content)
        except yaml.YAMLError as e:
            raise ValueError(f"Invalid YAML: {e}")

        if not data:
            return self.parser.context

        # Load generators
        generators = data.get('generators', {})
        if isinstance(generators, dict):
            for name, props in generators.items():
                dom = props.get('dom', 0)
                cod = props.get('cod', 0)
                self.parser.context.add_generator(name, dom, cod)
        elif isinstance(generators, list):
             for item in generators:
                # Expecting list of dicts like [{name: f, dom: 2, cod: 1}] or similar
                # But dict format is cleaner: { f: {dom: 2, cod: 1} }
                pass

        # Load lets
        lets = data.get('let', {})
        if isinstance(lets, dict):
            for name, expr in lets.items():
                term = self.parser.parse_term(expr)
                if term:
                    self.parser.context.add_let(name, term)
                else:
                    print(f"Failed to parse term for let {name}: {expr}")

        # Load rules
        rules = data.get('rules', {})
        if isinstance(rules, dict):
            for name, props in rules.items():
                lhs_str = props.get('lhs')
                rhs_str = props.get('rhs')
                if lhs_str and rhs_str:
                    lhs = self.parser.parse_term(lhs_str)
                    rhs = self.parser.parse_term(rhs_str)
                    if lhs and rhs:
                        self.parser.context.add_rule(name, lhs, rhs)
                    else:
                        print(f"Failed to parse terms for rule {name}")

        return self.parser.context
