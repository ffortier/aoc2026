#!/usr/bin/env bash
main() {
    local -a lines
    local -i square_count=0
    local -i i j k
    mapfile -t lines

    for (( i = 0; i < ${#lines[@]}; ++i ))
    do
        line="${lines[i]}"
        for (( j = 0; j < ${#line}; ++j ))
        do
            for (( k = 1; k < ${#line} - i; ++k ))
            do
                check_square $i $j $k && (( ++square_count ))
            done
        done
    done

    echo $square_count
}

check_square() {
    local -i i=$1
    local -i j=$2
    local -i k=$3
    local l1="${lines[i]}"
    local l2="${lines[i+k]}"

    [[ "${l1:j:1}" == "#" ]] || return 1
    [[ "${l2:j:1}" == "#" ]] || return 1
    [[ "${l1:j+k:1}" == "#" ]] || return 1
    [[ "${l2:j+k:1}" == "#" ]] || return 1

    return 0
}

main < input03.txt

