#!/usr/bin/env bash
set -u

PASS=0
FAIL=0

check_reject() {
	local bin="$1"
	local label="$2"
	local expect_substr="$3"
	shift 3

	local err rc
	err=$("$bin" "$@" 2>&1 >/dev/null)
	rc=$?

	if [ "$rc" -eq 0 ]; then
		echo "[FAIL] $bin :: $label (expected non-zero exit, got 0)"
		FAIL=$((FAIL + 1))
		return
	fi
	if ! printf '%s\n' "$err" | head -n 1 | grep -qx "Error"; then
		echo "[FAIL] $bin :: $label (stderr did not start with 'Error': $err)"
		FAIL=$((FAIL + 1))
		return
	fi
	if [ -n "$expect_substr" ] && ! printf '%s\n' "$err" | grep -q "$expect_substr"; then
		echo "[FAIL] $bin :: $label (expected '$expect_substr', got: $err)"
		FAIL=$((FAIL + 1))
		return
	fi
	PASS=$((PASS + 1))
}

TMPDIR_BER=$(mktemp -d /tmp/so_long_dir.XXXXXX.ber)
TMP_EMPTY=$(mktemp /tmp/so_long_empty.XXXXXX.ber)
TMP_TRAIL_NL=$(mktemp /tmp/so_long_trail.XXXXXX.ber)
trap 'rm -rf "$TMPDIR_BER" "$TMP_EMPTY" "$TMP_TRAIL_NL"' EXIT
printf '11111\n1PCE1\n11111\n\n' > "$TMP_TRAIL_NL"

for BIN in ./so_long ./so_long_bonus; do
	if [ ! -x "$BIN" ]; then
		echo "Binary $BIN not found. Run 'make && make bonus' first." >&2
		exit 1
	fi

	echo "=== Testing $BIN: CLI & edge cases ==="
	check_reject "$BIN" "no args" "Usage:"
	check_reject "$BIN" "too many args" "Usage:" a.ber b.ber
	check_reject "$BIN" "empty arg" "Usage:" ""
	check_reject "$BIN" "bare .ber" ".ber extension" ".ber"
	check_reject "$BIN" "dir/.ber" ".ber extension" "dir/.ber"
	check_reject "$BIN" "wrong suffix .ber.txt" ".ber extension" "map.ber.txt"
	check_reject "$BIN" "non-existent ./ path" "Failed to open" "./does_not_exist.ber"
	check_reject "$BIN" "directory named *.ber" "Failed to read" "$TMPDIR_BER"
	check_reject "$BIN" "empty file" "empty" "$TMP_EMPTY"
	check_reject "$BIN" "trailing blank line" "rectangular" "$TMP_TRAIL_NL"

	echo "=== Testing $BIN: invalid maps (assets/maps/invalids/) ==="
	for map in assets/maps/invalids/*; do
		check_reject "$BIN" "$(basename "$map")" "" "$map"
	done

	echo "=== Testing $BIN: BFS & relative ./ path regressions ==="
	check_reject "$BIN" "./ blocked collectible" "unreachable" "./assets/maps/invalids/map-collectible-blocked.ber"
	check_reject "$BIN" "./ blocked exit" "unreachable" "./assets/maps/invalids/map-exit-blocked.ber"
	check_reject "$BIN" "./ trapped player" "unreachable" "./assets/maps/invalids/map-player-trapped.ber"
done

if command -v valgrind >/dev/null 2>&1; then
	echo "=== Valgrind leak checks on error paths ==="
	for BIN in ./so_long ./so_long_bonus; do
		for map in \
			"./assets/maps/invalids/map-empty-line2.ber" \
			"./assets/maps/invalids/map-missing-W-1.ber" \
			"./assets/maps/invalids/map-extra-parameter-1.ber" \
			"./assets/maps/invalids/map-collectible-blocked.ber" \
			"./assets/maps/invalids/map-invalid-big.ber"; do
			vg_out=$(valgrind --leak-check=full --show-leak-kinds=all \
				--errors-for-leak-kinds=all --error-exitcode=42 \
				"$BIN" "$map" 2>&1 >/dev/null)
			vg_rc=$?
			if [ "$vg_rc" -eq 42 ]; then
				echo "[FAIL] valgrind $BIN $(basename "$map")"
				printf '%s\n' "$vg_out" | tail -n 15
				FAIL=$((FAIL + 1))
			else
				PASS=$((PASS + 1))
			fi
		done
	done
fi

echo "----------------------------------------"
echo "Passed: $PASS | Failed: $FAIL"
[ "$FAIL" -eq 0 ]
