#!/usr/bin/env bash
set -u

BIN="./so_long"
PASS=0
FAIL=0

if [ ! -x "$BIN" ]; then
	echo "Binary $BIN not found. Run 'make' first." >&2
	exit 1
fi

check_reject() {
	local label="$1"
	local expect_substr="$2"
	shift 2

	local err rc
	err=$("$BIN" "$@" 2>&1 >/dev/null)
	rc=$?

	if [ "$rc" -eq 0 ]; then
		echo "[FAIL] $label (expected non-zero exit, got 0)"
		FAIL=$((FAIL + 1))
		return
	fi
	if ! printf '%s\n' "$err" | head -n 1 | grep -qx "Error"; then
		echo "[FAIL] $label (stderr did not start with 'Error': $err)"
		FAIL=$((FAIL + 1))
		return
	fi
	if [ -n "$expect_substr" ] && ! printf '%s\n' "$err" | grep -q "$expect_substr"; then
		echo "[FAIL] $label (expected '$expect_substr', got: $err)"
		FAIL=$((FAIL + 1))
		return
	fi
	PASS=$((PASS + 1))
}

TMPDIR_BER=$(mktemp -d /tmp/so_long_dir.XXXXXX.ber)
TMP_EMPTY=$(mktemp /tmp/so_long_empty.XXXXXX.ber)
TMP_TRAIL_NL=$(mktemp /tmp/so_long_trail.XXXXXX.ber)
TMP_ENEMY_BLK=$(mktemp /tmp/so_long_enemy_blk.XXXXXX.ber)
trap 'rm -rf "$TMPDIR_BER" "$TMP_EMPTY" "$TMP_TRAIL_NL" "$TMP_ENEMY_BLK"' EXIT
printf '11111\n1PCE1\n11111\n\n' > "$TMP_TRAIL_NL"
printf '1111111\n1P0X1C1\n10001E1\n1111111\n' > "$TMP_ENEMY_BLK"

echo "=== CLI & edge cases ==="
check_reject "no args" "Usage:"
check_reject "too many args" "Usage:" a.ber b.ber
check_reject "empty arg" "Usage:" ""
check_reject "bare .ber" ".ber extension" ".ber"
check_reject "dir/.ber" ".ber extension" "dir/.ber"
check_reject "wrong suffix .ber.txt" ".ber extension" "map.ber.txt"
check_reject "non-existent ./ path" "Failed to open" "./does_not_exist.ber"
check_reject "directory named *.ber" "Failed to read" "$TMPDIR_BER"
check_reject "empty file" "empty" "$TMP_EMPTY"
check_reject "trailing blank line" "rectangular" "$TMP_TRAIL_NL"

echo "=== Invalid maps (maps/invalid/) ==="
for map in maps/invalid/*; do
	check_reject "$(basename "$map")" "" "$map"
done

echo "=== BFS & enemy-map regressions ==="
check_reject "./ blocked collectible" "unreachable" "./maps/invalid/blocked_collectible.ber"
check_reject "./ blocked exit" "unreachable" "./maps/invalid/blocked_exit.ber"
check_reject "./ blocked player" "unreachable" "./maps/invalid/blocked_player.ber"
check_reject "blocked coin on enemy map" "unreachable" "$TMP_ENEMY_BLK"

if command -v valgrind >/dev/null 2>&1; then
	echo "=== Valgrind leak checks on error paths ==="
	for map in \
		"./maps/invalid/empty_line_2.ber" \
		"./maps/invalid/missing_wall_1.ber" \
		"./maps/invalid/invalid_char_1.ber" \
		"./maps/invalid/blocked_collectible.ber" \
		"./maps/invalid/invalid_big.ber" \
		"$TMP_ENEMY_BLK"; do
		vg_out=$(valgrind --leak-check=full --show-leak-kinds=all \
			--errors-for-leak-kinds=all --error-exitcode=42 \
			"$BIN" "$map" 2>&1 >/dev/null)
		vg_rc=$?
		if [ "$vg_rc" -eq 42 ]; then
			echo "[FAIL] valgrind $(basename "$map")"
			printf '%s\n' "$vg_out" | tail -n 15
			FAIL=$((FAIL + 1))
		else
			PASS=$((PASS + 1))
		fi
	done
fi

echo "----------------------------------------"
echo "Passed: $PASS | Failed: $FAIL"
[ "$FAIL" -eq 0 ]
