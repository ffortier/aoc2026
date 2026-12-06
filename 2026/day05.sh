#/usr/bin/env bash
main() {
    local -i max_depth="$1"
    local -a buttons
    local -a instructions
    local -A solutions
    local button
    local -i n sum=0

    read -ra buttons

    for button in "${buttons[@]}"
    do
        instructions+=(
            "$(parse_instruction "$button")"
        )
    done

    local commands=(
        "generate 0 <<< 0"
    )

    while [[ ${#commands} -gt 0 ]]
    do
        eval "${commands[0]}"
        unset 'commands[0]'
        commands=("${commands[@]}")
    done

    for n in "${!solutions[@]}"
    do
        (( sum += n ))
    done

    echo $sum
}

generate() {
    local -i depth=$1
    local -i state
    local ins

    read -r state
    (( state < 10000 )) || return 0

    if [[ -v "solutions[$state]" ]]; then
        local old_depth=${solutions[$state]}
        (( old_depth <= depth )) && return 0
    fi
echo $depth $state

    solutions[$state]="$depth"

    (( max_depth < 0 || depth < max_depth )) || return 0

    for ins in "${instructions[@]}"
    do
        commands+=(
            "generate $((depth+1)) < <(eval '$ins' <<< $state)"
        )
    done
}

parse_instruction() {
    local button="$1"
    local len="${#button}"

    [[ "$button" =~ '['*']' ]] || {
        echo "bad input $button">&2
        return 1
    }

    button="${button:1:len-2}"
    (( len -= 2 ))

    case "$button" in
        [0-9])
            echo code_A "$button"
            ;;
        '*'[0-9])
            echo code_mul "${button#'*'}"
            ;; 
        '/'[0-9])
            echo code_div "${button#'/'}"
            ;;
        [0-9]'->'[0-9])
            echo code_rpl \
                "${button%%'->'*}" \
                "${button##*'->'}"
            ;;
        *)
            echo "code_$button"
            ;;
    esac
}

trim0() {
    local num
    
    while read -r num
    do
        while [[ "$num" =~ ^'0'.* ]]
        do
            num="${num:1}"
        done
        echo "${num:-0}"
    done
}

code_A() { 
    local -i a=$1
    local -i b

    while read -r b
    do
        echo "$b$a" | trim0
    done
}

code_mul() {
    local -i a=$1
    local -i b

    while read -r b
    do
        echo "$(( b * a ))"
    done
}

code_div() {
    local -i a=$1
    local -i b

    while read -r b
    do
        echo "$(( b / a ))"
    done
}

code_rpl() {
    local -i a=$1 b=$2
    local c

    while read -r c
    do
        echo "${c//$a/$b}" | trim0
    done
}

code_oct() {
    local -i a
    local b=""
    local -i r

    while read -r a
    do
        while (( a > 0 ))
        do
            (( r = a % 8 ))
            (( a = a / 8 ))

            b="$r$b"
        done
        echo "${b:-0}"
    done
}

code_bksp() {
    local a
    while read -r a
    do
        a="${a%?}"
        echo "${a:-0}"
    done
}


main 3 <<< '[9] [*9] [/2] [1->9] [oct] [bksp]'
main 3 < input05.txt
main -1 < input05.txt

