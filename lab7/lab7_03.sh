#!/bin/bash
# Exercise Text taken from: https://www.skenz.it/os/lab07
# Realize a bash script that:
# takes in input (from command line or from standard input) 
# the name of a directory
# renames all the files and all the directories contained in the directory, 
# so that the new names are identical to the original ones but consist of only lowercase letters.

read dirname

# parameter check
if [ ! -d $dirname ]; then
    echo "A directory name is required!"
    exit 1 
fi

files=$(ls $dirname -1)

for file in $files
do
    # handsome substitution with tr
    new_name=$(echo $file | tr [A-Z] [a-z])

    # mv is rename... errors go into nothing...
    mv "$dirname$file" "$dirname$new_name" 2>/dev/null
done

exit 0