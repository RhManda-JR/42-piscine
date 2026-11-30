#!/bin/bash
# Lance ./bsq sur toutes les cartes de maps/ et compare avec les fichiers .expected
# Usage (depuis le dossier bsq/) : bash tools/run_tests.sh

cd "$(dirname "$0")/.." || exit 1
BIN=./bsq
if [ ! -x "$BIN" ]; then
    echo "Le binaire $BIN n'existe pas : lance d'abord 'make'."
    exit 1
fi

ok=0
ko=0

check() {
    # $1 = nom du test, $2 = sortie obtenue (fichier), $3 = sortie attendue (fichier)
    if cmp -s "$2" "$3"; then
        echo "  [OK] $1"
        ok=$((ok + 1))
    else
        echo "  [KO] $1"
        echo "       attendu :"; sed 's/^/         | /' "$3"
        echo "       obtenu  :"; sed 's/^/         | /' "$2"
        ko=$((ko + 1))
    fi
}

tmp=$(mktemp)
exp=$(mktemp)

echo "== Cartes valides et invalides (un fichier a la fois)"
for map in maps/valid/* maps/invalid/*; do
    case "$map" in *.expected) continue ;; esac
    $BIN "$map" > "$tmp" 2>/dev/null
    check "$map" "$tmp" "$map.expected"
done

echo "== Lecture sur l'entree standard (./bsq < carte)"
$BIN < maps/valid/01_subject_example > "$tmp" 2>/dev/null
check "stdin redirection" "$tmp" maps/valid/01_subject_example.expected
cat maps/valid/06_tie_top_left | $BIN > "$tmp" 2>/dev/null
check "stdin pipe" "$tmp" maps/valid/06_tie_top_left.expected

echo "== Plusieurs fichiers (ligne vide entre chaque resultat)"
{ cat maps/valid/02_one_empty_cell.expected; echo; \
  cat maps/invalid/01_empty_file.expected; echo; \
  cat maps/valid/07_one_line.expected; } > "$exp"
$BIN maps/valid/02_one_empty_cell maps/invalid/01_empty_file maps/valid/07_one_line > "$tmp" 2>/dev/null
check "3 fichiers" "$tmp" "$exp"

echo "== Fichier qui n'existe pas"
echo "map error" > "$exp"
$BIN fichier_qui_n_existe_pas > "$tmp" 2>/dev/null
check "fichier inexistant" "$tmp" "$exp"

rm -f "$tmp" "$exp"
echo
echo "Resultat : $ok OK, $ko KO"
[ "$ko" -eq 0 ]
