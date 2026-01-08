#!/usr/bin/env python3
import os
import sys
import json
import requests
import yaml
import argparse

API_URL = "https://jules.googleapis.com/v1alpha"

def spawn_task(api_key, source_name, task_file, branch="main"):
    with open(task_file, 'r') as f:
        # Task files are YAML with frontmatter-like structure or just YAML
        content = f.read()
        try:
            # Handle YAML with possible --- delimiters
            task_data = yaml.safe_load(content.split('---')[-1])
        except Exception as e:
            print(f"Error parsing {task_file}: {e}")
            return

    title = task_data.get('title', os.path.basename(task_file))
    prompt = content # Pass the whole file as context

    # Environment setup instruction for Jules
    setup_instruction = (
        "IMPORTANT: Before starting, run ./.agent/tasks/jules_env_setup.sh "
        "to set up titi-sh environment.\n\n"
    )

    payload = {
        "title": title,
        "prompt": setup_instruction + prompt,
        "sourceContext": {
            "source": source_name,
            "githubRepoContext": {
                "startingBranch": branch
            }
        },
        "automationMode": "AUTO_CREATE_PR"
    }

    headers = {
        "Content-Type": "application/json",
        "X-Goog-Api-Key": api_key
    }

    print(f"Spawning task: {title}...")
    response = requests.post(f"{API_URL}/sessions", headers=headers, json=payload)
    
    if response.status_code == 200:
        data = response.json()
        print(f"Successfully spawned! Session ID: {data.get('id')}")
        print(f"URL: https://jules.google.com/session/{data.get('id')}")
        return data.get('id')
    else:
        print(f"Error spawning task: {response.status_code}")
        print(response.text)
        return None

def main():
    parser = argparse.ArgumentParser(description="Spawn Titi tasks to Jules API")
    parser.add_argument("--key", required=True, help="Jules API Key")
    parser.add_argument("--source", help="Source name (e.g. sources/github/owner/repo)")
    parser.add_argument("--tasks", nargs='+', help="Task files to spawn")
    parser.add_argument("--list-sources", action="store_true", help="List available sources")

    args = parser.parse_args()

    headers = {"X-Goog-Api-Key": args.key}

    if args.list_sources:
        response = requests.get(f"{API_URL}/sources", headers=headers)
        if response.status_code == 200:
            sources = response.json().get('sources', [])
            for src in sources:
                print(f"NAME: {src['name']} (ID: {src['id']})")
        else:
            print(f"Error listing sources: {response.status_code}")
            print(response.text)
        return

    if not args.source:
        print("Error: --source is required to spawn tasks.")
        return

    if not args.tasks:
        print("Error: --tasks is required.")
        return

    for task_file in args.tasks:
        spawn_task(args.key, args.source, task_file)

if __name__ == "__main__":
    main()
