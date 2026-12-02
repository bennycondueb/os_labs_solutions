#!/bin/bash
# Exercise Text taken from: https://www.skenz.it/os/lab07
# Realize a bash script that:
# 
# takes in input (from command line or from standard input) 
# the name of a file
# prints (in the screen) the number of characters 
# of the longest line and the number of lines of the file.
# Suppose that rows of the file do not contain spaces.

read filename
let max=0
# given our assumption, we can iterate like this
for x in $(cat $filename)
do
    # simple check if the number of words is bigger
    # than the max we already have
    temp=$(echo $x | wc -m)
    let "num=$temp"
    if [ $max -le $num ]; then
        let "max=$num"
    fi
done
echo "Longest number of characters in a line: $max"
echo -n "Number of lines of $filename"": "; wc -l $filename | cut -d " " -f 1

exit 0