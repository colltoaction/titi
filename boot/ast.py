#!/usr/bin/env python3
import sys
import json

class Node:
    def __init__(self, type_name, value=None):
        self.type = type_name
        self.value = value
        self.children = []
        self.anchor = None
        self.tag = None

    def to_dict(self):
        res = {"type": self.type}
        if self.value is not None: res["value"] = self.value
        if self.anchor: res["anchor"] = self.anchor
        if self.tag: res["tag"] = self.tag
        if self.children:
            res["children"] = [c.to_dict() for c in self.children]
        return res

def parse_yaml_ast(text):
    # Very simple line-based YAML parser to produce an AST
    lines = text.splitlines()
    root = Node("STREAM")
    current_doc = None
    
    stack = [(root, -1)] # (node, indent)
    
    for line in lines:
        stripped = line.strip()
        if not stripped or stripped.startswith('#'): continue
        
        indent = len(line) - len(line.lstrip())
        
        if stripped.startswith('---'):
            current_doc = Node("DOCUMENT")
            root.children.append(current_doc)
            stack = [(current_doc, -1)]
            continue
            
        if current_doc is None:
            current_doc = Node("DOCUMENT")
            root.children.append(current_doc)
            stack = [(current_doc, -1)]

        # Pop stack based on indent
        while len(stack) > 1 and indent <= stack[-1][1]:
            stack.pop()

        parent = stack[-1][0]
        
        if stripped.startswith('- '):
            item_node = Node("SEQUENCE_ITEM")
            if parent.type != "SEQUENCE":
                seq_node = Node("SEQUENCE")
                parent.children.append(seq_node)
                parent = seq_node
                stack.append((seq_node, indent))
            
            parent.children.append(item_node)
            val = stripped[2:].strip()
            if val:
                item_node.children.append(Node("SCALAR", val))
            stack.append((item_node, indent + 2))
            
        elif ':' in stripped:
            key, val = stripped.split(':', 1)
            key = key.strip()
            val = val.strip()
            
            if parent.type != "MAPPING":
                map_node = Node("MAPPING")
                parent.children.append(map_node)
                parent = map_node
                stack.append((map_node, indent))
            
            pair_node = Node("PAIR")
            parent.children.append(pair_node)
            pair_node.children.append(Node("SCALAR", key))
            
            if val:
                pair_node.children.append(Node("SCALAR", val))
                stack.append((pair_node, indent + 2))
            else:
                stack.append((pair_node, indent))
        else:
            parent.children.append(Node("SCALAR", stripped))

    return root

def main():
    input_text = sys.stdin.read()
    if not input_text:
        return
    ast = parse_yaml_ast(input_text)
    print(json.dumps(ast.to_dict(), indent=2))

if __name__ == "__main__":
    main()
