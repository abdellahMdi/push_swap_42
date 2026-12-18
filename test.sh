MAX=0; MIN=999999; SUM=0; COUNT=50; SIZE=100
for i in $(seq 1 $COUNT); do
    ARG=$(seq -1000 1000 | shuf -n $SIZE | tr '\n' ' ')
    OPS=$(./push_swap $ARG)
    RES=$(echo "$OPS" | ./checker_linux $ARG)
    LINES=$(echo "$OPS" | wc -l)
    if [ "$RES" != "OK" ]; then
        echo "FAIL ($RES) on ARG: $ARG"
        break
    fi
    SUM=$((SUM + LINES))
    [ $LINES -gt $MAX ] && MAX=$LINES
    [ $LINES -lt $MIN ] && MIN=$LINES
done
echo "Tested $COUNT runs of $SIZE numbers | Min: $MIN | Avg: $((SUM / COUNT)) | Max: $MAX"

