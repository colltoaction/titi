#!/usr/bin/env python3
"""
Titi REPL - Interactive YAML Programming Environment
A categorical REPL for the titi monoidal computer.
"""

import os
import sys
import subprocess
import readline
import tempfile
from pathlib import Path
from typing import Optional, List, Dict, Any

class TitiREPL:
    """Interactive REPL for Titi YAML programming."""
    
    def __init__(self, parser_path: str = "./titi"):
        self.parser_path = parser_path
        self.history_file = Path.home() / ".titi_history"
        self.context: Dict[str, Any] = {}
        self.multiline_buffer: List[str] = []
        self.in_multiline = False
        
        # Setup readline for history and editing
        self._setup_readline()
        
    def _setup_readline(self):
        """Configure readline for command history and editing."""
        try:
            if self.history_file.exists():
                readline.read_history_file(str(self.history_file))
            readline.set_history_length(1000)
            
            # Tab completion (basic)
            readline.parse_and_bind("tab: complete")
            
            # Save history on exit
            import atexit
            atexit.register(self._save_history)
        except Exception as e:
            print(f"# Warning: Could not setup readline: {e}", file=sys.stderr)
    
    def _save_history(self):
        """Save command history to file."""
        try:
            readline.write_history_file(str(self.history_file))
        except Exception:
            pass
    
    def parse_yaml(self, yaml_content: str) -> Optional[str]:
        """Parse YAML content using the titi parser."""
        try:
            result = subprocess.run(
                [self.parser_path],
                input=yaml_content.encode('utf-8'),
                capture_output=True,
                timeout=5
            )
            
            if result.returncode == 0:
                return result.stdout.decode('utf-8')
            else:
                error = result.stderr.decode('utf-8')
                return f"--- # error\n{error}"
        except subprocess.TimeoutExpired:
            return "--- # error\ntimeout: Parser took too long\n"
        except Exception as e:
            return f"--- # error\nexception: {str(e)}\n"
    
    def handle_command(self, line: str) -> bool:
        """Handle REPL meta-commands. Returns True if should continue."""
        if not line.startswith(':'):
            return True
        
        cmd = line[1:].strip().lower()
        
        if cmd in ['quit', 'exit', 'q']:
            print("# Goodbye!")
            return False
        
        elif cmd in ['help', 'h', '?']:
            self.show_help()
        
        elif cmd == 'clear':
            os.system('clear' if os.name != 'nt' else 'cls')
        
        elif cmd == 'context':
            print("--- # context")
            for key, value in self.context.items():
                print(f"{key}: {value}")
        
        elif cmd == 'reset':
            self.context.clear()
            print("# Context reset")
        
        elif cmd == 'multiline':
            self.in_multiline = not self.in_multiline
            status = "enabled" if self.in_multiline else "disabled"
            print(f"# Multiline mode {status}")
        
        elif cmd == 'version':
            result = subprocess.run([self.parser_path, '--boot'], capture_output=True)
            print(result.stdout.decode('utf-8'))
        
        elif cmd.startswith('load '):
            filepath = cmd[5:].strip()
            self.load_file(filepath)
        
        elif cmd.startswith('save '):
            filepath = cmd[5:].strip()
            self.save_context(filepath)
        
        else:
            print(f"# Unknown command: {cmd}")
            print("# Type :help for available commands")
        
        return True
    
    def show_help(self):
        """Display REPL help information."""
        help_text = """
--- # Titi REPL Help
commands:
  :help, :h, :?      - Show this help
  :quit, :exit, :q   - Exit the REPL
  :clear             - Clear the screen
  :context           - Show current context
  :reset             - Reset context
  :multiline         - Toggle multiline mode
  :version           - Show titi version
  :load <file>       - Load and execute a YAML file
  :save <file>       - Save current context to file

usage:
  - Type YAML directly at the prompt
  - Use --- to start a document
  - Use ... to end multiline input
  - Press Ctrl+D on empty line to exit

examples:
  # Simple scalar
  > hello: world
  
  # Tagged node
  > --- !titi
  > name: example
  
  # Flow collections
  > [1, 2, 3]
  > {a: 1, b: 2}

features:
  - Command history (up/down arrows)
  - Line editing (readline)
  - Multiline input support
  - Context preservation
  - File loading/saving
"""
        print(help_text)
    
    def load_file(self, filepath: str):
        """Load and execute a YAML file."""
        try:
            with open(filepath, 'r') as f:
                content = f.read()
            
            print(f"# Loading {filepath}...")
            result = self.parse_yaml(content)
            if result:
                print(result)
        except FileNotFoundError:
            print(f"# Error: File not found: {filepath}")
        except Exception as e:
            print(f"# Error loading file: {e}")
    
    def save_context(self, filepath: str):
        """Save current context to a YAML file."""
        try:
            with open(filepath, 'w') as f:
                f.write("--- # Titi context snapshot\n")
                for key, value in self.context.items():
                    f.write(f"{key}: {value}\n")
            print(f"# Context saved to {filepath}")
        except Exception as e:
            print(f"# Error saving context: {e}")
    
    def process_input(self, line: str):
        """Process a line of input."""
        # Handle multiline mode
        if self.in_multiline:
            if line.strip() == '...':
                # End multiline input
                yaml_content = '\n'.join(self.multiline_buffer)
                self.multiline_buffer.clear()
                self.in_multiline = False
                
                result = self.parse_yaml(yaml_content)
                if result:
                    print(result, end='')
            else:
                self.multiline_buffer.append(line)
            return
        
        # Check for multiline start
        if line.strip().startswith('---') or line.strip().startswith('|') or line.strip().startswith('>'):
            self.in_multiline = True
            self.multiline_buffer.append(line)
            return
        
        # Single line processing
        result = self.parse_yaml(line)
        if result:
            print(result, end='')
    
    def run(self):
        """Run the REPL main loop."""
        # Check if parser exists
        if not os.path.exists(self.parser_path):
            print(f"# Error: Parser not found at {self.parser_path}")
            print(f"# Please run 'make' to build the parser first")
            return 1
        
        # Print banner
        print("--- # Titi REPL 1.5.2026")
        print("# Type :help for commands, :quit to exit")
        print()
        
        try:
            while True:
                try:
                    # Prompt
                    if self.in_multiline:
                        prompt = "... "
                    else:
                        prompt = ">>> "
                    
                    line = input(prompt)
                    
                    # Handle commands
                    if line.startswith(':'):
                        if not self.handle_command(line):
                            break
                        continue
                    
                    # Process YAML input
                    if line.strip():
                        self.process_input(line)
                
                except EOFError:
                    print()
                    break
                except KeyboardInterrupt:
                    print()
                    if self.in_multiline:
                        self.multiline_buffer.clear()
                        self.in_multiline = False
                        print("# Multiline input cancelled")
                    continue
        
        except Exception as e:
            print(f"# Fatal error: {e}", file=sys.stderr)
            return 1
        
        return 0


def main():
    """Main entry point for the REPL."""
    import argparse
    
    parser = argparse.ArgumentParser(description="Titi REPL - Interactive YAML Programming")
    parser.add_argument('--parser', default='./titi', help='Path to titi parser binary')
    parser.add_argument('--load', help='Load a YAML file on startup')
    parser.add_argument('--version', action='store_true', help='Show version and exit')
    
    args = parser.parse_args()
    
    if args.version:
        subprocess.run([args.parser, '--boot'])
        return 0
    
    repl = TitiREPL(parser_path=args.parser)
    
    if args.load:
        repl.load_file(args.load)
    
    return repl.run()


if __name__ == '__main__':
    sys.exit(main())
