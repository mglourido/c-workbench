#!/bin/sh
# Experimento 1: influencia de N en la inserción (clave=id, hash2, a=1).
#resumen: el codigo automatiza " gcc $CFLAGS -DN=$N -o "$BIN/rec" HashRecolocacion/*.c "
#-O acelera la compilacion porque gcc organiza mejor
#-o "<nombre archivo>" dice como se llama la salida
#-DN=$N le dice -D a gcc que trata el define donde esta N como el valor que le quiera dar
#HashRecolocacion/*.c lo que se tiene que compilar
CFLAGS="-O2 -Wall"
BIN=$(mktemp -d)
trap 'rm -rf "$BIN"' EXIT

ENC="18000 17989 12000 12007 11200 11197"
REC="22500 22501 18000 17989 12000 12007"

echo "== ENCADENAMIENTO (clave=id, hash2) =="
for N in $ENC; do
  gcc $CFLAGS -DN=$N -o "$BIN/enc" HashEncadenamiento/*.c || exit 1
  printf "N=%-6s L=%.4f  " "$N" "$(echo "9000 $N" | awk '{print $1/$2}')"
  printf '1\n2\n' | "$BIN/enc" | grep -a 'ColisionesI' | tr "\n" " "
  echo
done

echo "== RECOLOCACION lineal a=1 (clave=id, hash2) =="
for N in $REC; do
  gcc $CFLAGS -DN=$N -o "$BIN/rec" HashRecolocacion/*.c || exit 1
  printf "N=%-6s L=%.4f  " "$N" "$(echo "9000 $N" | awk '{print $1/$2}')"
  printf '1\n2\n1\n1\n' | "$BIN/rec" | grep -a -E 'ColisionesI|PasosExtraI' | tr "\n" " "
  echo
done
