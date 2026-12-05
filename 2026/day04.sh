#/usr/bin/env bash
colors=(r o y g b v)

main() {
    local -i instruction_count=0

    while read -r barcode
    do
        [[ -n "$barcode" ]] || continue
        resolve_barcode "$barcode"
    done

    echo $instruction_count
}

resolve_barcode() {
    local barcode="$1"
    local -i i

    for (( i = 1; i < ${#barcode}; i++ ))
    do
        resolve_barcode_len "$barcode" $i && break
    done

    (( instruction_count+=i ))
}

resolve_barcode_len() {
    local barcode="$1"
    local len="$2"
    local pattern="${barcode:0:$len}"

    barcode="${barcode:$len}"

    while (( ${#barcode} > 0 ))
    do
        match_pattern "${barcode:0:$len}" || return 1
        barcode="${barcode:$len}"
    done

    return 0
}

match_pattern() {
    local sub="$1"
    local -i i
    local a b

    for (( i = 0; i < ${#sub}; i++ ))
    do
        a="${pattern:i:1}"
        b="${sub:i:1}"
        [[ "$a" == "$b" ]] && continue
        [[ "$b" == '?' ]] && continue

        if [[ "$a" == '?' ]]
        then
            pattern="${pattern:0:i}$b${pattern:i+1}"
            continue
        fi

        return 1
    done

    return 0
}

single_barcode() {
    local line

    while read -r line
    do 
        [[ -n "$line" ]] || continue
        printf "%s" "$line"
    done

    printf "\n"
}

# 16 (3 + 2 + 5 + 4 + 1 + 1)
main << eof
rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???
eof

main < input04.txt


single_barcode < input04.txt | main
