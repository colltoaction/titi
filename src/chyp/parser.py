import re
from typing import List, Tuple, Optional
from .term import Context, Term, Generator, Identity, Swap, Permutation, Sequential, Parallel

class Parser:
    def __init__(self):
        self.context = Context()

    def parse(self, text: str):
        lines = text.strip().split('\n')
        for line in lines:
            self.parse_line(line)

    def parse_line(self, line: str):
        line = line.split('#')[0].strip()
        if not line:
            return

        if line.startswith('gen '):
            self.parse_gen(line)
        elif line.startswith('let '):
            self.parse_let(line)
        elif line.startswith('rule '):
            self.parse_rule(line)
        elif line.startswith('rewrite '):
            # Rewrites are more complex, just parsing the structure for now
            pass
        else:
            # Maybe an expression evaluation?
            pass

    def parse_gen(self, line: str):
        # gen f : 2 -> 1
        m = re.match(r'gen\s+(\w+)\s*:\s*(\d+)\s*->\s*(\d+)', line)
        if m:
            name, dom, cod = m.groups()
            self.context.add_generator(name, int(dom), int(cod))
        else:
            print(f"Error parsing gen: {line}")

    def parse_let(self, line: str):
        # let a = (g * h) ; (h * f)
        m = re.match(r'let\s+(\w+)\s*=\s*(.+)', line)
        if m:
            name, expr_str = m.groups()
            term = self.parse_term(expr_str)
            if term:
                self.context.add_let(name, term)
        else:
            print(f"Error parsing let: {line}")

    def parse_rule(self, line: str):
        # rule assoc : f * id ; f = id * f ; f
        m = re.match(r'rule\s+(\w+)\s*:\s*(.+?)\s*=\s*(.+)', line)
        if m:
            name, lhs_str, rhs_str = m.groups()
            lhs = self.parse_term(lhs_str)
            rhs = self.parse_term(rhs_str)
            if lhs and rhs:
                self.context.add_rule(name, lhs, rhs)
        else:
            print(f"Error parsing rule: {line}")

    def parse_term(self, expr_str: str) -> Optional[Term]:
        # Basic recursive descent or shunting yard for * and ;
        # Precedence: * binds tighter than ;
        # Parentheses supported

        tokens = self._tokenize(expr_str)
        return self._parse_expr(tokens)

    def _tokenize(self, expr_str: str) -> List[str]:
        # Add spaces around operators and parens
        expr_str = expr_str.replace(';', ' ; ')
        expr_str = expr_str.replace('*', ' * ')
        expr_str = expr_str.replace('(', ' ( ')
        expr_str = expr_str.replace(')', ' ) ')
        expr_str = expr_str.replace('[', ' [ ')
        expr_str = expr_str.replace(']', ' ] ')
        expr_str = expr_str.replace(',', ' , ')

        return [t for t in expr_str.split() if t]

    def _parse_expr(self, tokens: List[str]) -> Optional[Term]:
        # Parse sequential composition (lowest precedence)
        left = self._parse_term_parallel(tokens)
        if not left:
            return None

        while tokens and tokens[0] == ';':
            tokens.pop(0) # consume ;
            right = self._parse_term_parallel(tokens)
            if right:
                left = Sequential(left, right)
            else:
                return None
        return left

    def _parse_term_parallel(self, tokens: List[str]) -> Optional[Term]:
        # Parse parallel composition
        left = self._parse_atom(tokens)
        if not left:
            return None

        while tokens and tokens[0] == '*':
            tokens.pop(0) # consume *
            right = self._parse_atom(tokens)
            if right:
                left = Parallel(left, right)
            else:
                return None
        return left

    def _parse_atom(self, tokens: List[str]) -> Optional[Term]:
        if not tokens:
            return None

        t = tokens.pop(0)

        if t == '(':
            term = self._parse_expr(tokens)
            if tokens and tokens[0] == ')':
                tokens.pop(0)
                return term
            else:
                print("Missing closing parenthesis")
                return None
        elif t == 'id':
            return Identity(1)
        elif t == 'sw':
            # Check for sw[indices]
            if tokens and tokens[0] == '[':
                tokens.pop(0) # consume [
                indices = []
                while tokens and tokens[0] != ']':
                    if tokens[0] == ',':
                        tokens.pop(0)
                        continue
                    try:
                        indices.append(int(tokens.pop(0)))
                    except ValueError:
                        print("Invalid index in sw[...] ")
                        return None
                if tokens and tokens[0] == ']':
                    tokens.pop(0)
                    return Permutation(indices)
                else:
                    print("Missing closing bracket for sw")
                    return None
            return Swap()
        elif t in self.context.generators:
            return self.context.generators[t]
        elif t in self.context.vars:
            return self.context.vars[t]
        else:
            print(f"Unknown token: {t}")
            return None
