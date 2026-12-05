#/usr/bin/env bash
main() {
    local -i l w h 
    local area s1 s2 s3
    local volume p1 p2 p3
    local total=0 ribbon=0
    while IFS=x read -r l w h
    do
        (( s1 = l * w ))
        (( s2 = w * h ))
        (( s3 = h * l ))
        (( p1 = l + l + w + w ))
        (( p2 = w + w + h + h ))
        (( p3 = h + h + l + l ))
        (( volume = l * w * h ))
        (( area = 2 * s1 + 2 * s2 + 2 * s3 ))
        if (( s1 <= s2 && s1 <= s3 )); then
            (( area += s1 ))
        elif (( s2 <= s1 && s2 <= s3 )); then
            (( area += s2 ))
        else
            (( area += s3 ))
        fi
        (( total += area ))
        if (( p1 <= p2 && p1 <= p3 )); then
            (( ribbon += p1 + volume ))
        elif (( p2 <= p1 && p2 <= p3 )); then
            (( ribbon += p2 + volume ))
        else
            (( ribbon += p3 + volume ))
        fi
    done
    echo "$total $ribbon"
}

main < d2.txt

