#!/usr/bin/env bash
main() {
    local -a lines
    local -i square_count=0
    local -i i j k l
    mapfile -t lines

    echo

    for (( i = 0; i < ${#lines[@]}; ++i ))
    do
        printf "\r%d/%d" $((1+i)) ${#lines[@]}
        line="${lines[i]}"
        for (( j = 0; j < ${#line}; ++j ))
        do
            [[ "${line:j:1}" == "#" ]] || continue
            for (( k = 1; k < ${#line} - i; ++k ))
            do
                for (( l = -k; l < k; l++ ))
                do
                    check_square $i $j $k $l && (( ++square_count ))
                done
            done
        done
    done

    echo
    echo $square_count
}

check_square() {
    local -i i=$1
    local -i j=$2
    local -i k=$3
    local -i l=$4
    local l1="${lines[i]}"
    local l2="${lines[i+l]}"
    local l3="${lines[i+k]}"
    local l4="${lines[i+k+l]}"

    (( j-l >= 0 )) || return 1
    (( i+l >= 0 )) || return 1
    [[ "${l1:j:1}" == "#" ]] || return 1
    [[ "${l2:j+k:1}" == "#" ]] || return 1
    [[ "${l3:j-l:1}" == "#" ]] || return 1
    [[ "${l4:j-l+k:1}" == "#" ]] || return 1

    #echo $i-$j $((i+l))-$((j+k)) $((i+k))-$((j-l)) $((i+k+l))-$((j-l+k)) >&2
    return 0
}

main << eof
#..#
.##.
.##.
#..#
eof

main << eof
..#....
....#..
.#....#
...#...
#....#.
..#....
....#..
eof

main << eof
#######
#######
#######
#######
#######
#######
#######
eof

main < input03.txt

