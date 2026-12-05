#/usr/bin/env bash
p1() {
    count=0
    while read -n 1 c
    do
        [[ -n "$c" ]] || continue
        case $c in
            '(') (( ++count )) ;;
            ')') (( --count )) ;;
        esac
    done
    echo $count
}
p2() {
    count=0
    position=0
    while read -n 1 c
    do
        [[ -n "$c" ]] || continue
        (( ++position ))
        case $c in
            '(') (( ++count )) ;;
            ')') (( --count )) ;;
        esac
        (( count == -1 )) && break
    done
    echo $position
}
p1 < d1.txt
p2 < d1.txt
