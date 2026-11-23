#!/bin/sh
# Experimento 5: eficiencia de la búsqueda (nPasosExtraB), Tabla 7.
export LC_ALL=C
CFLAGS="-O2 -Wall"
BIN=$(mktemp -d)
trap 'rm -rf "$BIN"' EXIT

NS="22500 22501 18000 17989 12000 12007"

# clave según la función hash: hash1/hash2 -> id (1), hash3 -> teléfono (2)
clave() { [ "$1" = 3 ] && echo 2 || echo 1; }

echo "== ENCADENAMIENTO: nPasosExtraB =="
for FH in 1 2 3; do
  printf "hash%s\n" "$FH"
  for N in $NS; do
    gcc $CFLAGS -DN=$N -o "$BIN/enc" HashEncadenamiento/*.c || exit 1
    OUT=$(printf '%s\n%s\n' "$(clave $FH)" "$FH" | "$BIN/enc")
    B=$(echo "$OUT" | grep -a 'PasosExtraB' | awk '{print $2}')
    printf "  N=%-6s L=%.4f  nPasosExtraB=%s\n" "$N" "$(echo "9000 $N" | awk '{print $1/$2}')" "$B"
  done
done

# $1=tipoR (1 lineal a=1, 2 cuadrática)
recol() {
  for FH in 1 2 3; do
    printf "hash%s\n" "$FH"
    for N in $NS; do
      gcc $CFLAGS -DN=$N -o "$BIN/rec" HashRecolocacion/*.c || exit 1
      if [ "$1" = 1 ]; then
        IN=$(printf '%s\n%s\n1\n1\n' "$(clave $FH)" "$FH")
      else
        IN=$(printf '%s\n%s\n2\n' "$(clave $FH)" "$FH")
      fi
      OUT=$(printf '%s\n' "$IN" | "$BIN/rec")
      I=$(echo "$OUT" | grep -a 'PasosExtraI' | awk '{print $2}')
      B=$(echo "$OUT" | grep -a 'PasosExtraB' | awk '{print $2}')
      ERR=$(echo "$OUT" | grep -a -c 'ERROR')
      printf "  N=%-6s L=%.4f  nPasosExtraB=%-10s (nPasosExtraI=%s)" "$N" \
        "$(echo "9000 $N" | awk '{print $1/$2}')" "$B" "$I"
      [ "$ERR" -gt 0 ] && printf " (!) %s inserciones sin hueco" "$ERR"
      echo
    done
  done
}

echo "== RECOLOCACION SIMPLE (a=1): nPasosExtraB =="
recol 1
echo "== RECOLOCACION CUADRATICA: nPasosExtraB =="
recol 2
