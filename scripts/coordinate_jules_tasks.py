#!/usr/bin/env python3
import time
import requests
import yaml
import logging
import argparse
import os
import sys
from datetime import datetime
from typing import Dict, Optional

API_URL = "https://jules.googleapis.com/v1alpha"

class JulesCoordinator:
    def __init__(self, api_key, source, task_dir):
        self.api_key = api_key
        self.source = source
        self.task_dir = task_dir
        self.sessions = {}  # task_name -> session_data
        self.setup_logging()
        
        # Define tasks and dependencies
        self.tasks = {
            'task_0': 'jules_task_0_refactor_common.yaml',
            'task_1': 'jules_task_1_run_language_grammar.yaml',
            'task_2': 'jules_task_2_run_language_execution.yaml',
            'task_3': 'jules_task_3_stage1_tools.yaml',
            'task_4': 'jules_task_4_stage2_selfhost.yaml',
            'task_5': 'jules_task_5_chyp_integration.yaml'
        }
        
        # Initialize session tracking
        for task in self.tasks:
            self.sessions[task] = {
                'session_id': None,
                'status': 'pending', 
                'pr_url': None,
                'spawn_time': None
            }

    def setup_logging(self):
        log_dir = 'var/log'
        os.makedirs(log_dir, exist_ok=True)
        logging.basicConfig(
            filename=os.path.join(log_dir, 'jules_coordinator.log'),
            level=logging.INFO,
            format='%(asctime)s [%(levelname)s] %(message)s',
            datefmt='%Y-%m-%dT%H:%M:%SZ'
        )
        # Also log to stdout
        console = logging.StreamHandler()
        console.setLevel(logging.INFO)
        formatter = logging.Formatter('%(asctime)s [%(levelname)s] %(message)s')
        console.setFormatter(formatter)
        logging.getLogger('').addHandler(console)

    def spawn_task(self, task_name):
        """Spawn a task and return session ID"""
        task_file = os.path.join(self.task_dir, self.tasks[task_name])
        logging.info(f"Spawning task: {task_name} from {task_file}")
        
        try:
            with open(task_file, 'r') as f:
                content = f.read()
                # Parse frontmatter/yaml to get title
                try:
                    task_data = yaml.safe_load(content.split('---')[-1]) if '---' in content else yaml.safe_load(content)
                    title = task_data.get('title', task_name)
                except:
                    title = task_name

            setup_instruction = (
                "IMPORTANT: Before starting, run ./.agent/tasks/jules_env_setup.sh "
                "to set up titi-sh environment.\n\n"
            )

            payload = {
                "title": title,
                "prompt": setup_instruction + content,
                "sourceContext": {
                    "source": self.source,
                    "githubRepoContext": {
                        "startingBranch": "main"
                    }
                },
                "automationMode": "AUTO_CREATE_PR"
            }

            headers = {
                "Content-Type": "application/json",
                "X-Goog-Api-Key": self.api_key
            }

            response = requests.post(f"{API_URL}/sessions", headers=headers, json=payload)
            
            if response.status_code == 200:
                data = response.json()
                session_id = data.get('id')
                logging.info(f"Successfully spawned {task_name}! Session ID: {session_id}")
                self.sessions[task_name]['session_id'] = session_id
                self.sessions[task_name]['status'] = 'running'
                self.sessions[task_name]['spawn_time'] = datetime.now()
                return session_id
            else:
                logging.error(f"Error spawning {task_name}: {response.status_code} - {response.text}")
                return None
        except Exception as e:
            logging.error(f"Exception spawning {task_name}: {e}")
            return None

    def get_session_status(self, session_id):
        """Poll Jules API for session status"""
        url = f"{API_URL}/sessions/{session_id}"
        headers = {"X-Goog-Api-Key": self.api_key}
        try:
            response = requests.get(url, headers=headers)
            if response.status_code == 200:
                return response.json()
            else:
                logging.warning(f"Error checking status for {session_id}: {response.status_code}")
                return None
        except Exception as e:
            logging.warning(f"Exception checking status for {session_id}: {e}")
            return None

    def check_pr_created(self, task_name, session_data):
        """Check if PR has been created from session output"""
        if not session_data or 'outputs' not in session_data:
            return False
            
        for output in session_data['outputs']:
            if 'pullRequest' in output:
                pr_url = output['pullRequest']['url']
                if pr_url != self.sessions[task_name]['pr_url']:
                    self.sessions[task_name]['pr_url'] = pr_url
                    logging.info(f"PR Created for {task_name}: {pr_url}")
                return True
        return False

    def is_spawned(self, task_name):
        return self.sessions[task_name]['session_id'] is not None

    def is_complete(self, task_name):
        # A task is conceptually complete when it has created a PR or reached COMPLETED state
        # For coordination purposes, we mainly care if the work is done (PR created)
        return self.sessions[task_name]['pr_url'] is not None

    def monitor_sessions(self):
        """Main monitoring loop"""
        logging.info("Starting Jules Coordinator Monitoring Loop")
        
        # Initial spawn of Task 0
        if not self.is_spawned('task_0'):
            self.spawn_task('task_0')

        while True:
            all_done = True
            
            for task_name, data in self.sessions.items():
                if data['session_id']:
                    # Poll status if running
                    current_status = self.get_session_status(data['session_id'])
                    if current_status:
                        # Update status
                        api_state = current_status.get('state', 'UNKNOWN')
                        
                        # Check for PR creation
                        pr_created = self.check_pr_created(task_name, current_status)
                        
                        if pr_created:
                            data['status'] = 'completed'
                        elif api_state == 'FAILED':
                            data['status'] = 'failed'
                            logging.error(f"Task {task_name} FAILED!")
                        else:
                            data['status'] = api_state.lower() # running, etc.

                if data['status'] != 'completed':
                    all_done = False

            self.handle_dependencies()
            self.report_status()
            
            if all_done:
                logging.info("All tasks completed successfully!")
                break
                
            time.sleep(30)

    def handle_dependencies(self):
        """Spawn dependent tasks when prerequisites complete"""
        # Rule 1: Tasks 1, 2, 3, 5 depend on Task 0
        if self.is_complete('task_0'):
            for task in ['task_1', 'task_2', 'task_3', 'task_5']:
                if not self.is_spawned(task):
                    logging.info(f"Task 0 complete. Spawning {task}...")
                    self.spawn_task(task)
        
        # Rule 2: Task 4 depends on Task 2
        if self.is_complete('task_2'):
            if not self.is_spawned('task_4'):
                logging.info("Task 2 complete. Spawning task_4...")
                self.spawn_task('task_4')

    def report_status(self):
        """Print status table to console"""
        # Clear screen/move cursor up (optional, keeping simple log for now)
        pass 
        # But we do log a summary table periodically
        logging.info("-" * 60)
        logging.info(f"{'TASK':<10} | {'STATUS':<15} | {'PR URL'}")
        logging.info("-" * 60)
        for task, data in self.sessions.items():
            status = data['status']
            pr = data.get('pr_url', 'Pending...') if data.get('pr_url') else '---'
            logging.info(f"{task:<10} | {status:<15} | {pr}")
        logging.info("-" * 60)

def main():
    parser = argparse.ArgumentParser(description="Coordinate Jules Tasks")
    parser.add_argument("--key", required=True, help="Jules API Key")
    parser.add_argument("--source", required=True, help="Source name (e.g. sources/github/owner/repo)")
    parser.add_argument("--task-dir", default=".agent/tasks", help="Directory containing task files")
    
    args = parser.parse_args()
    
    coordinator = JulesCoordinator(args.key, args.source, args.task_dir)
    coordinator.monitor_sessions()

if __name__ == "__main__":
    main()
