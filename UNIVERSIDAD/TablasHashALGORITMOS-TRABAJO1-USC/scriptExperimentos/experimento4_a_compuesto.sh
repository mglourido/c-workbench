#!/bin/sh
# Experimento 4 (complemento): efecto de "a" cuando N es compuesto.
export LC_ALL=C
CFLAGS="-O2 -Wall"
BIN=$(mktemp -d)
trap 'rm -rf "$BIN"' EXIT
N=12003
gcc $CFLAGS -DN=$N -o "$BIN/rec" HashRecolocacion/*.c || exit 1
echo "== N=$N (3*4001) L=$(echo "9000 $N" | awk '{printf "%.4f", $1/$2}') clave=id hash2 lineal =="
for A in 1 3 7 4001; do
  OUT=$(printf '1\n2\n1\n%s\n' "$A" | "$BIN/rec")
  COL=$(echo "$OUT" | grep -a 'ColisionesI' | awk '{print $2}')
  PAS=$(echo "$OUT" | grep -a 'PasosExtraI' | awk '{print $2}')
  ERR=$(echo "$OUT" | grep -a -c 'ERROR')
  printf "  a=%-5s nColisionesI=%-6s nPasosExtraI=%-10s" "$A" "$COL" "$PAS"
  [ "$ERR" -gt 0 ] && printf " (!) %s inserciones sin hueco" "$ERR"
  echo
done
