#!/bin/bash
# Exercise text taken from: https://www.skenz.it/os/lab07
# A textual file (ASCII) has a not definite format, i.e., it
# includes an indefinite number of rows, each of which contains an indefinite number of strings. 
# Realize a bash script that prints on standard output the absolute frequency 
# of all the strings contained in the files.
# Example:
# With the following input file:
# 
# input.txt
# the imagination of nature is far
# far greater than the imagination
# of man
# (by Richard P. Feynman)
# 
# the script must print (in a not defined order):
# 
# the 2
# imagination 2
# of 2
# nature 1
# is 1
# far 2
# greater 1
# than 1
# man 1
# Suppose that the name of the input file is passed from the command line, 
# but in the case it is not present, the name of the file must be read from standard input.
# 
# Suggestions:
# 
# use two vectors, one to store words, and one to store the absolute frequency of the corresponding words
# read the content of the file with the construct for-in + cat

# Parameters check + var initialization
filename=""
words=()
counts=()
length_words="0"
if [ $# -ne 1 ]; then 
    echo "Input the filename!"; read filename
else
    filename=$1
fi

# for each word in the filename
for word in $(cat $filename)
do
    # loop to check if we have the word already
    # + flag for adding it
    tmp=0
    flag="FALSE"
    for known in ${words[*]}
    do
        if [ $word = $known ]; then 
            let "counts[$tmp]=${counts[$tmp]}+1"
            flag="TRUE"
            break
        fi
        let "tmp=$tmp+1"
    done

    if [ $flag = "FALSE" ]; then
        words[$length_words]="$word"
        counts[$length_words]=1
        let "length_words=$length_words+1"
    fi

done

# Cool Output
echo "Word Frequency Count: "
for ((i = 0; i < length_words; i++))
do
    echo "${words[$i]}:${counts[$i]}"
done

exit 0
