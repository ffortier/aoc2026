#!/usr/bin/env bash
script='
NR <= 3 { printf "%d *", $2 }
END { print "1" }
'

cat input01.txt \
    | sort \
    | uniq -c \
    | sort -r \
    | awk "$script" \
    | bc

cat input01.txt \
    | sort \
    | uniq -c \
    | sort \
    | awk "$script" \
    | bc

