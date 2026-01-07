import yaml
import sys

def extract(filename, key, outname):
    with open(filename, 'r') as f:
        data = yaml.safe_load(f)
        if isinstance(data, dict) and key in data:
            with open(outname, 'w') as out:
                out.write(data[key])
            print(f"Extracted {key} from {filename} to {outname}")
        else:
            print(f"Key {key} not found in {filename}")

if __name__ == "__main__":
    if len(sys.argv) < 4:
        print("Usage: extract.py <in.yaml> <key> <out.file>")
        sys.exit(1)
    extract(sys.argv[1], sys.argv[2], sys.argv[3])
