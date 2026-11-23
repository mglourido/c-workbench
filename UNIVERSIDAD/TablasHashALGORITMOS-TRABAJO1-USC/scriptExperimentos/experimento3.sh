#!/bin/sh
# Experimento 3: influencia de la clave en la inserción (clave=teléfono, hash3).
export LC_ALL=C
CFLAGS="-O2 -Wall"
BIN=$(mktemp -d)
trap 'rm -rf "$BIN"' EXIT

ENC="18000 17989 12000 12007 11200 11197"
REC="22500 22501 18000 17989 12000 12007"

echo "== ENCADENAMIENTO (clave=telefono, hash3) =="
for N in $ENC; do
  gcc $CFLAGS -DN=$N -o "$BIN/enc" HashEncadenamiento/*.c || exit 1
  printf "N=%-6s L=%.4f  " "$N" "$(echo "9000 $N" | awk '{print $1/$2}')"
  printf '2\n3\n' | "$BIN/enc" | grep -a 'ColisionesI' | tr "\n" " "
  echo
done

echo "== RECOLOCACION lineal a=1 (clave=telefono, hash3) =="
for N in $REC; do
  gcc $CFLAGS -DN=$N -o "$BIN/rec" HashRecolocacion/*.c || exit 1
  printf "N=%-6s L=%.4f  " "$N" "$(echo "9000 $N" | awk '{print $1/$2}')"
  printf '2\n3\n1\n1\n' | "$BIN/rec" | grep -a -E 'ColisionesI|PasosExtraI' | tr "\n" " "
  echo
done
