#!/bin/bash

# Containers to test
containers=("map" "set" "multimap" "multiset")

# Range of values for the second and third arguments
arg2_values=(1000 5000 10000 20000)
arg3_values=(100 500 1000 5000)

# Output file for results
output_file="test_results.txt"

# Clear the output file
echo "Running tests..." > "$output_file"

# Loop through each container
for container in "${containers[@]}"; do
    echo "Testing container: $container" >> "$output_file"
    
    # Loop through each combination of arg2 and arg3
    for arg2 in "${arg2_values[@]}"; do
        for arg3 in "${arg3_values[@]}"; do
            echo "Running: ./monkey.sh $container $arg2 $arg3"
            ./monkey.sh "$container" "$arg2" "$arg3" >> "$output_file" 2>&1
            
            # Check if the command failed
            if [ $? -ne 0 ]; then
                echo "Test failed for: $container $arg2 $arg3" >> "$output_file"
            else
                echo "Test passed for: $container $arg2 $arg3" >> "$output_file"
            fi
        done
    done
done

echo "All tests completed. Results saved to $output_file."