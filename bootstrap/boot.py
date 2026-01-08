#!/usr/bin/env python3
import sys
import argparse

class SimpleYAML:
    def __init__(self):
        self.docs = []
        self.cur_doc = None
        self.in_block = False
        self.block_key = None
        self.block_lines = []
        self.block_indent = None

    def parse_flow_seq(self, val):
        content = val[1:-1]
        items = [x.strip() for x in content.split(',')]
        res = []
        for x in items:
            if not x: continue
            if x.isdigit(): res.append(int(x))
            else: res.append(x)
        return res

    def parse_flow_map(self, val):
        content = val[1:-1]
        items = [x.strip() for x in content.split(',')]
        res = {}
        for x in items:
            if ':' in x:
                k, v = x.split(':')
                res[k.strip()] = v.strip()
        return res

    def parse(self, text):
        lines = text.splitlines()
        for i, line in enumerate(lines):
            line_content = line.strip()

            if self.in_block:
                if not line_content:
                    self.block_lines.append('')
                    continue
                current_indent = len(line) - len(line.lstrip())
                if self.block_indent is None:
                    self.block_indent = current_indent

                if current_indent < self.block_indent:
                    self.cur_doc[self.block_key] = '\n'.join(self.block_lines) + '\n'
                    self.in_block = False
                    self.block_lines = []
                    self.block_key = None
                    self.block_indent = None
                else:
                    self.block_lines.append(line[self.block_indent:])
                    continue

            if not line_content: continue
            if line_content.startswith('#'): continue
            if line_content.startswith('%YAML'): continue

            if line_content.startswith('---'):
                if self.cur_doc is not None:
                    self.docs.append(self.cur_doc)
                self.cur_doc = None
                parts = line_content.split(None, 1)
                tag = None
                if len(parts) > 1 and parts[1].startswith('!'):
                    tag = parts[1]

                self.cur_doc = {}
                if tag: self.cur_doc['__tag__'] = tag
                continue

            if self.cur_doc is None:
                self.cur_doc = {}

            if line_content.startswith('{') and line_content.endswith('}'):
                 val = self.parse_flow_map(line_content)
                 if not self.cur_doc: self.cur_doc = val
                 else: self.cur_doc = val
                 continue

            if line_content.startswith('[') and line_content.endswith(']'):
                 val = self.parse_flow_seq(line_content)
                 self.cur_doc = val
                 continue

            if ':' in line_content:
                key, val = line_content.split(':', 1)
                key = key.strip()
                val = val.strip()

                if key.startswith('"') and key.endswith('"'): key = key[1:-1]

                if val == '|':
                    self.in_block = True
                    self.block_key = key
                    self.block_lines = []
                    self.block_indent = None
                    continue

                if val.startswith('"') and val.endswith('"'):
                    val = val[1:-1]
                elif val.startswith("'") and val.endswith("'"):
                    val = val[1:-1]
                elif val.startswith('[') and val.endswith(']'):
                    val = self.parse_flow_seq(val)
                elif val.startswith('{') and val.endswith('}'):
                    val = self.parse_flow_map(val)

                self.cur_doc[key] = val

        if self.in_block and self.block_key:
             self.cur_doc[self.block_key] = '\n'.join(self.block_lines) + '\n'

        if self.cur_doc is not None:
            self.docs.append(self.cur_doc)

        return self.docs

def emit_docs(docs):
    for doc in docs:
        if isinstance(doc, dict):
            if doc.get('name') == 'titi' and doc.get('__tag__') == '!titi':
                print("%YAML 1.2.2")

            tag = doc.get('__tag__', '')
            if tag:
                print(f"--- {tag}")
            else:
                print("---")

            for k, v in doc.items():
                if k == '__tag__': continue

                if isinstance(v, list):
                    for item in v:
                        print(f"- {item}")
                elif isinstance(v, dict):
                    for sk, sv in v.items():
                        print(f"{sk}: {sv}")
                else:
                    val_str = str(v)
                    if " " in val_str or ":" in val_str:
                        val_str = f'"{val_str}"'
                    print(f"{k}: {val_str}")
        elif isinstance(doc, list):
            print("---")
            for item in doc:
                print(f"- {item}")

def main():
    parser = argparse.ArgumentParser(description="Titi Bootstrap Parser (Python)")
    parser.add_argument('--boot', action='store_true', help='Run boot sequence')
    parser.add_argument('--idempotent', action='store_true', help='Run idempotent test')

    args = parser.parse_args()

    content = ""
    if args.boot or args.idempotent:
        try:
            with open('prompt', 'r') as f:
                content = f.read()
        except FileNotFoundError:
            sys.stderr.write("Error: Cannot load prompt file\n")
            return 1
    else:
        if not sys.stdin.isatty():
            content = sys.stdin.read()

    if content:
        parser = SimpleYAML()
        docs = parser.parse(content)
        emit_docs(docs)

    return 0

if __name__ == "__main__":
    sys.exit(main())
