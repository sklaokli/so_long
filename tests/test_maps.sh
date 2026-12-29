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

echo "=== CLI & path edge cases ==="
check_reject "no args" "Usage:"
check_reject "too many args" "Usage:" a.ber b.ber
check_reject "empty arg" "Usage:" ""
check_reject "bare .ber" ".ber extension" ".ber"
check_reject "dir/.ber" ".ber extension" "dir/.ber"
check_reject "wrong suffix .ber.txt" ".ber extension" "map.ber.txt"
check_reject "non-existent ./ path" "Failed to open" "./does_not_exist.ber"

TMPDIR_BER=$(mktemp -d /tmp/so_long_dir.XXXXXX.ber)
trap 'rm -rf "$TMPDIR_BER"' EXIT
check_reject "directory named *.ber" "empty" "$TMPDIR_BER"

echo "=== Invalid maps (assets/maps/invalids/) ==="
for map in assets/maps/invalids/*; do
	check_reject "$(basename "$map")" "" "$map"
done

echo "=== Flood-fill & relative ./ path regression checks ==="
check_reject "./ blocked collectible" "unreachable" "./assets/maps/invalids/map-collectible-blocked.ber"
check_reject "./ blocked exit" "unreachable" "./assets/maps/invalids/map-exit-blocked.ber"
check_reject "./ trapped player" "unreachable" "./assets/maps/invalids/map-player-trapped.ber"

if command -v valgrind >/dev/null 2>&1; then
	echo "=== Valgrind leak checks on error paths ==="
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
