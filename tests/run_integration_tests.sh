#!/usr/bin/env bash
set -e

BIN="./huffman"
ASSETS="tests/assets"
mkdir -p "$ASSETS"

GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m'

echo "========================================"
echo " Running End-to-End Integration Tests   "
echo "========================================"

run_valgrind() {
    valgrind --leak-check=full --error-exitcode=1 "$@" > /dev/null
}

# 1. Test: Help flag returns 0 and prints to stdout
echo -n "[TEST] -h and --help options... "
run_valgrind $BIN -h
run_valgrind $BIN --help
echo -e "${GREEN}PASS${NC}"

# 2. Test: Invalid CLI flags must return non-zero exit code
echo -n "[TEST] Invalid CLI flag combinations... "
set +e
$BIN > /dev/null 2>&1 && exit 1
$BIN -a -d -f a -o b > /dev/null 2>&1 && exit 1
$BIN -a -o b > /dev/null 2>&1 && exit 1
$BIN -a -f a > /dev/null 2>&1 && exit 1
$BIN -x > /dev/null 2>&1 && exit 1
set -e
echo -e "${GREEN}PASS${NC}"

# 3. Test: Roundtrip Text File
echo -n "[TEST] Full roundtrip compression on text file... "
ORIG="$ASSETS/e2e_text_orig.txt"
ARCH="$ASSETS/e2e_text.bin"
REST="$ASSETS/e2e_text_restored.txt"

echo "The quick brown fox jumps over the lazy dog. 1234567890! Repeating pattern: AABBCCDDEE" > "$ORIG"
run_valgrind $BIN -a -f "$ORIG" -o "$ARCH"
run_valgrind $BIN -d -f "$ARCH" -o "$REST"

diff -u "$ORIG" "$REST"
rm -f "$ORIG" "$ARCH" "$REST"
echo -e "${GREEN}PASS${NC}"

# 4. Test: Roundtrip Empty File (0 bytes)
echo -n "[TEST] Full roundtrip compression on empty file (0 bytes)... "
ORIG_EMPTY="$ASSETS/e2e_empty_orig.txt"
ARCH_EMPTY="$ASSETS/e2e_empty.bin"
REST_EMPTY="$ASSETS/e2e_empty_restored.txt"

touch "$ORIG_EMPTY"
run_valgrind $BIN -a -f "$ORIG_EMPTY" -o "$ARCH_EMPTY"
run_valgrind $BIN -d -f "$ARCH_EMPTY" -o "$REST_EMPTY"

diff -u "$ORIG_EMPTY" "$REST_EMPTY"
rm -f "$ORIG_EMPTY" "$ARCH_EMPTY" "$REST_EMPTY"
echo -e "${GREEN}PASS${NC}"

# 5. Test: Roundtrip Binary File (Random Bytes)
echo -n "[TEST] Full roundtrip compression on binary payload... "
ORIG_BIN="$ASSETS/e2e_random.bin"
ARCH_BIN="$ASSETS/e2e_random_arch.bin"
REST_BIN="$ASSETS/e2e_random_restored.bin"

head -c 2048 /dev/urandom > "$ORIG_BIN"
run_valgrind $BIN -a -f "$ORIG_BIN" -o "$ARCH_BIN"
run_valgrind $BIN -d -f "$ARCH_BIN" -o "$REST_BIN"

cmp "$ORIG_BIN" "$REST_BIN"
rm -f "$ORIG_BIN" "$ARCH_BIN" "$REST_BIN"
echo -e "${GREEN}PASS${NC}"

echo "========================================"
echo -e "${GREEN} All Integration Tests Passed Successfully! ${NC}"
echo "========================================"