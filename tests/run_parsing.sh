#!/bin/bash
# Parsing tests: builds the parser (tests/parse_main.c, no window, no display
# needed) with AddressSanitizer and runs every map.
#   tests/maps/valid/*.cub         must exit 0 and print nothing
#   tests/maps/invalid/*.cub       must exit 1, print "Error" first, no sanitizer report
#   bad arguments (none, two, wrong extension, directory, missing file): same as invalid
#   a generated 1000x1000 map      must parse (huge map)
#   tests/maps/invalid_load/*.cub  broken .xpm files: the parser accepts them, the
#                                  game must refuse them before opening a window.
#                                  Needs a display; skipped without one.
# Run from anywhere: tests/run_parsing.sh

cd "$(dirname "$0")/.." || exit 1
TMP=$(mktemp -d)
BIN=$TMP/cub3d_asan
GAME=$TMP/cub3d_game_asan
trap 'rm -rf "$TMP"' EXIT

# build the libraries through our Makefile: only if missing, so the next
# `make` does not relink cub3D (minilibx's own Makefile always rebuilds)
make -s libft/libft.a minilibx-linux/libmlx.a >/dev/null 2>&1 || exit 1
cc -g -std=gnu17 -fsanitize=address,undefined -Iinc -Ilibft -Iminilibx-linux \
	tests/parse_main.c src/parsing/*.c src/render/*.c src/utils/*.c \
	libft/libft.a minilibx-linux/libmlx.a -lXext -lX11 -lm -o "$BIN" || exit 1

pass=0
fail=0
# check <binary> <expected exit code> <arguments...>
check()
{
	local bin=$1 want=$2 out rc name
	shift 2
	name="${*:-<no argument>}"
	out=$("$bin" "$@" 2>&1 >/dev/null)
	rc=$?
	if [ "$rc" -ne "$want" ] || echo "$out" | grep -q "Sanitizer\|runtime error"; then
		echo "FAIL $name (rc=$rc) $(echo "$out" | head -1)"
		fail=$((fail + 1))
	elif [ "$want" -eq 1 ] && [ "$(echo "$out" | head -1)" != "Error" ]; then
		echo "FAIL $name (no 'Error' header)"
		fail=$((fail + 1))
	elif [ "$want" -eq 0 ] && [ -n "$out" ]; then
		echo "FAIL $name (unexpected output: $out)"
		fail=$((fail + 1))
	else
		pass=$((pass + 1))
	fi
}

for f in tests/maps/valid/*.cub; do check "$BIN" 0 "$f"; done
for f in tests/maps/invalid/*.cub; do check "$BIN" 1 "$f"; done

# bad arguments
mkdir "$TMP/dir.cub"
cp tests/maps/valid/basic.cub "$TMP/basic.txt"
check "$BIN" 1
check "$BIN" 1 tests/maps/valid/basic.cub tests/maps/valid/basic.cub
check "$BIN" 1 "$TMP/basic.txt"
check "$BIN" 1 "$TMP/dir.cub"
check "$BIN" 1 tests/maps
check "$BIN" 1 "$TMP/does_not_exist.cub"

# huge map (generated: too big to keep in the repo)
{
	printf 'NO tests/textures/t.xpm\nSO tests/textures/t.xpm\n'
	printf 'WE tests/textures/t.xpm\nEA tests/textures/t.xpm\n'
	printf 'F 1,2,3\nC 1,2,3\n\n'
	awk 'BEGIN { n = 1000; w = ""; z = "";
		for (i = 0; i < n; i++) w = w "1";
		for (i = 0; i < n - 2; i++) z = z "0";
		print w; print "1N" substr(z, 2) "1";
		for (i = 2; i < n - 1; i++) print "1" z "1";
		print w }'
} > "$TMP/huge.cub"
check "$BIN" 0 "$TMP/huge.cub"

# broken .xpm files: need the real game (MiniLibX loads them)
if [ -n "$DISPLAY" ]; then
	cc -g -std=gnu17 -fsanitize=address,undefined -Iinc -Ilibft -Iminilibx-linux \
		src/main.c src/parsing/*.c src/render/*.c src/utils/*.c \
		libft/libft.a minilibx-linux/libmlx.a -lXext -lX11 -lm -o "$GAME" || exit 1
	for f in tests/maps/invalid_load/*.cub; do check "$GAME" 1 "$f"; done
else
	echo "skipped tests/maps/invalid_load (no display)"
fi

echo "passed: $pass  failed: $fail"
[ "$fail" -eq 0 ]
