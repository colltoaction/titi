#!/usr/bin/env python3
import sys
import argparse
import os
from src.chyp.parser import Parser
from src.chyp.loader import YAMLLoader

def main():
    parser = argparse.ArgumentParser(description="Chyp - Cospans of Hypergraphs of Processes")
    parser.add_argument('file', nargs='?', help='File to process')
    args = parser.parse_args()

    if args.file:
        try:
            with open(args.file, 'r') as f:
                content = f.read()

            ext = os.path.splitext(args.file)[1]
            if ext in ['.yaml', '.yml']:
                print(f"Loading YAML file: {args.file}")
                loader = YAMLLoader()
                context = loader.load(content)
            else:
                print(f"Loading Chyp file: {args.file}")
                p = Parser()
                p.parse(content)
                context = p.context

            print("Parsed successfully.")
            # Print known generators and rules
            print("Generators:")
            for name, gen in context.generators.items():
                print(f"  {name} : {gen.dom} -> {gen.cod}")
            print("Rules:")
            for name, rule in context.rules.items():
                print(f"  {name} : {rule.lhs} = {rule.rhs}")
        except Exception as e:
            print(f"Error: {e}")
            import traceback
            traceback.print_exc()
    else:
        # REPL mode (defaults to standard parser)
        print("Chyp REPL (minimal). Type 'exit' to quit.")
        p = Parser()
        while True:
            try:
                line = input("> ")
                if line.strip() == "exit":
                    break
                p.parse_line(line)
            except EOFError:
                break
            except Exception as e:
                print(f"Error: {e}")

if __name__ == "__main__":
    main()
