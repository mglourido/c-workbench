#!/bin/sh
# Experimento 2: influencia de la función hash en la inserción (clave=id, a=1).
export LC_ALL=C
CFLAGS="-O2 -Wall"
BIN=$(mktemp -d)
trap 'rm -rf "$BIN"' EXIT

ENC="18000 17989 12000 12007 11200 11197"
REC="22500 22501 18000 17989 12000 12007"

echo "== ENCADENAMIENTO (clave=id) =="
for N in $ENC; do
  gcc $CFLAGS -DN=$N -o "$BIN/enc" HashEncadenamiento/*.c || exit 1
  for FH in 1 2; do
    printf "N=%-6s L=%.4f hash%s  " "$N" "$(echo "9000 $N" | awk '{print $1/$2}')" "$FH"
    printf '1\n%s\n' "$FH" | "$BIN/enc" | grep -a 'ColisionesI' | tr "\n" " "
    echo
  done
done

echo "== RECOLOCACION lineal a=1 (clave=id) =="
for N in $REC; do
  gcc $CFLAGS -DN=$N -o "$BIN/rec" HashRecolocacion/*.c || exit 1
  for FH in 1 2; do
    printf "N=%-6s L=%.4f hash%s  " "$N" "$(echo "9000 $N" | awk '{print $1/$2}')" "$FH"
    printf '1\n%s\n1\n1\n' "$FH" | "$BIN/rec" | grep -a -E 'ColisionesI|PasosExtraI' | tr "\n" " "
    echo
  done
done
