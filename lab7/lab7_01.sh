#!/bin/bash
# Exercise text taken from: https://www.skenz.it/os/lab07
# Realize a bash script that receives three parameters from the command line:
# the name of a directory
# the name of a function
# the name of an output file.
# The script must:
# 
# search all the occurrences of function, 
# inside all the files of the sub-tree of the specified directory
# for each occurrence, store in the output file, the name of the file, 
# the number of the line, and the line in which the function appears
# in the output file, lines must be ordered taking into account 
# the name of the file (primary key) and the line number (secondary key).
#
# Write two versions of the script:
# 
# version 1: without the use of the statement for-in
# version 2: with the use of the statement for-in

# first and foremost, check of the number of parameters
if [ $# -ne 3 ]; then
    echo "Wrong number of parameters!"
    exit 1
fi

directory=$1
function=$2
outputfile=$3

# searching all occurences of function 
# inside the files ofthe subtree of specified directory
# PROBLEM: we "forget" about data of the files!
# occurences=$(find $directory -maxdepth 1 -type f -exec cat {} + | grep -E -a "$function")
occurences=$(find $directory -type f)

## -- FIRST VERSION with FOR, IN -- 
# OTHER IDEA: for each file in the directory, 
# we check if it mentions the function, 
# and act accordingly
for occ in $occurences
do 
    # H for the filename, n for the linenumber, a for the 
    # text processing, and both function and occ to 
    # make the grep properly work
    grep -H -n -a "$function" "$occ" >> "$outputfile"
done 

# sort based upon a "lambda", 
# first field is the first key, 
# second field second key, numeric
# both input and output are the same file
sort -t: -k1,1 -k2,2n -o "$outputfile" "$outputfile"

## -- SECOND VERSION WITHOUT FOR, IN -- 

# find $directory -maxdepth 1 -type f > /tmp/tmp.txt
# 
# while read x 
# do
#     grep -H -n -a "$function" "$occ" >> "$outputfile"
# done < /tmp/tmp.txt
# 
# sort -t: -k1,1 -k2,2n -o "$outputfile" "$outputfile"

exit 0
