#!/usr/bin/env python3

import subprocess
import sys
from collections import deque

def run_command(cmd):
    """Run a command and return its output lines and exit code."""
    try:
        result = subprocess.run(
            cmd, 
            shell=True, 
            capture_output=True, 
            text=True, 
            timeout=30  # 30 second timeout
        )
        return result.stdout.splitlines(keepends=True), result.returncode
    except subprocess.TimeoutExpired:
        print(f"Command timed out: {cmd}", file=sys.stderr)
        return [], -1
    except Exception as e:
        print(f"Error running command '{cmd}': {e}", file=sys.stderr)
        return [], -1

def print_context_and_diff(context, output_a, output_b, line_num, context_size):
    """Print the context and differences."""
    # Print context (previous matching lines)
    for line in context:
        print(line, end='')
    
    print(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> STREAMS DIFFER <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<")
    print(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> A <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<")
    
    # Print current line and context from A
    if line_num < len(output_a):
        print(output_a[line_num], end='')
        # Print additional context lines
        for i in range(1, context_size + 1):
            if line_num + i < len(output_a):
                print(output_a[line_num + i], end='')
    else:
        print("(stream A ended)")
    
    print(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> B <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<")
    
    # Print current line and context from B
    if line_num < len(output_b):
        print(output_b[line_num], end='')
        # Print additional context lines
        for i in range(1, context_size + 1):
            if line_num + i < len(output_b):
                print(output_b[line_num + i], end='')
    else:
        print("(stream B ended)")

def main():
    if len(sys.argv) < 3:
        print("Usage: python fifodiff.py <command_a> <command_b> [context_size]", file=sys.stderr)
        print("Invalid number of arguments", file=sys.stderr)
        return 1
    
    cmd_a = sys.argv[1]
    cmd_b = sys.argv[2]
    context_size = int(sys.argv[3]) if len(sys.argv) > 3 else 10
    
    # Run commands sequentially to avoid race conditions
    print(f"Running command A: {cmd_a}", file=sys.stderr)
    output_a, exit_a = run_command(cmd_a)
    
    print(f"Running command B: {cmd_b}", file=sys.stderr)
    output_b, exit_b = run_command(cmd_b)
    
    # Compare outputs line by line
    context = deque(maxlen=context_size)
    max_lines = max(len(output_a), len(output_b))
    
    for i in range(max_lines):
        line_a = output_a[i] if i < len(output_a) else None
        line_b = output_b[i] if i < len(output_b) else None
        
        # Check if lines differ
        if line_a != line_b:
            print_context_and_diff(context, output_a, output_b, i, context_size)
            print("KO")
            return 1
        
        # Lines match - add to context (only if both exist)
        if line_a is not None:
            context.append(line_a)
    
    # Check if both commands executed successfully
    if exit_a == 0 and exit_b == 0:
        print("OK")
        return 0
    else:
        print(f"Command exit codes - A: {exit_a}, B: {exit_b}", file=sys.stderr)
        print("KO")
        return 1

if __name__ == "__main__":
    sys.exit(main())