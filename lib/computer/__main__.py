import sys
import asyncio
from pathlib import Path
from .yaml import yaml, load
from .exec import execute, titi_runner
from .io import DEFAULT_HOOKS

async def main():
    if len(sys.argv) < 2:
        # Default to REPL if no arguments
        repl_yaml_path = Path(__file__).parent / "repl.yaml"
        if repl_yaml_path.exists():
            print(f"# Starting Categorical REPL from {repl_yaml_path}")
            diag = yaml(repl_yaml_path.read_text())
            await execute(diag, DEFAULT_HOOKS)
        else:
            print("Usage: python3 -m lib.computer <script.yaml>")
        return

    script_path = sys.argv[1]
    diag = yaml(Path(script_path).read_text())
    await execute(diag, DEFAULT_HOOKS)

if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        pass
