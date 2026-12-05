#!/usr/bin/env bash
waypoints='roygbv'
n="${#waypoints}"

run() {
    local prev_index="0"
    local dist=0
    local next prefix index gtindex

    while read -r -n 1 next
    do
        [[ -n "$next" ]] || continue
        prefix="${waypoints%"$next"*}"
        index="${#prefix}"
        gtindex=$index
        (( gtindex <= prev_index )) \
            && (( gtindex+=n ))
        (( dist+=gtindex - prev_index ))
        # echo $next $prev_index $index $dist
        prev_index="$index"
    done

    # file should end with empty line
    [[ -z "$next" ]] || {
        echo "unexpected: $next" >&2 
        exit 1
    }

    echo "$dist"
}

rearrange() {
    local -A cards
    local next

    while read -r -n 1 next
    do
        [[ -n "$next" ]] || continue
        (( cards[$next]++ ))
    done

    printf "%*s" "${cards['r']:-0}" "" | tr " " "r"
    printf "%*s" "${cards['v']:-0}" "" | tr " " "v"
    printf "%*s" "${cards['b']:-0}" "" | tr " " "b"
    printf "%*s" "${cards['g']:-0}" "" | tr " " "g"
    printf "%*s" "${cards['y']:-0}" "" | tr " " "y"
    printf "%*s" "${cards['o']:-0}" "" | tr " " "o"
    echo
}

run < input02.txt

rearrange < input02.txt | run
