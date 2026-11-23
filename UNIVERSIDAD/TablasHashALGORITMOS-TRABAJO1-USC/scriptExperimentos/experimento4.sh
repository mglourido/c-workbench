#!/bin/sh
# Experimento 4: influencia de la estrategia de recolocación en la inserción.
export LC_ALL=C
CFLAGS="-O2 -Wall"
A1=${1:-3}
A2=${2:-7}
BIN=$(mktemp -d)
trap 'rm -rf "$BIN"' EXIT

CLAVE=1   # 1 = id
FH=2      # hash2

# ejecuta una estrategia: $1=tipoR (1 lineal, 2 cuadrática), $2=a (solo lineal)
ejecutar() {
  if [ "$1" = 1 ]; then
    IN=$(printf '%s\n%s\n1\n%s\n' "$CLAVE" "$FH" "$2")
  else
    IN=$(printf '%s\n%s\n2\n' "$CLAVE" "$FH")
  fi
  OUT=$(printf '%s\n' "$IN" | "$BIN/rec")
  COL=$(echo "$OUT" | grep -a 'ColisionesI' | awk '{print $2}')
  PAS=$(echo "$OUT" | grep -a 'PasosExtraI' | awk '{print $2}')
  ERR=$(echo "$OUT" | grep -a -c 'ERROR')
  printf "nColisionesI=%-6s nPasosExtraI=%-10s" "$COL" "$PAS"
  # inserciones fallidas (la cuadrática puede no encontrar hueco si L>0,5)
  [ "$ERR" -gt 0 ] && printf " (!) %s inserciones sin hueco" "$ERR"
  echo
}

caso() {
  N=$1
  gcc $CFLAGS -DN=$N -o "$BIN/rec" HashRecolocacion/*.c || exit 1
  echo "== $2: N=$N L=$(echo "9000 $N" | awk '{printf "%.4f", $1/$2}') clave=id hash$FH =="
  printf "  simple (a=1)      "; ejecutar 1 1
  printf "  lineal (a=%-3s)    " "$A1"; ejecutar 1 "$A1"
  printf "  lineal (a=%-3s)    " "$A2"; ejecutar 1 "$A2"
  printf "  cuadratica        "; ejecutar 2
}

caso 22501 "CASO 1"
caso 12007 "CASO 2"
