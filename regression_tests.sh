#!/usr/bin/env bash
set -u

APP=./txtconcat
TEST_DIR=tests
PASS=0
FAIL=0

run_case() {
  local name="$1"
  local command="$2"
  local expected_code="$3"
  local output_file="$4"
  local expected_file="$5"

  rm -f "$TEST_DIR/result.txt"
  eval "$command" > "$TEST_DIR/stdout.txt" 2> "$TEST_DIR/stderr.txt"
  local code=$?

  if [ "$code" -ne "$expected_code" ]; then
    echo "[FAILED] $name => exit code $code, expected $expected_code"
    FAIL=$((FAIL + 1))
    return
  fi

  if [ -n "$output_file" ] && [ -n "$expected_file" ]; then
    if ! cmp -s "$output_file" "$expected_file"; then
      echo "[FAILED] $name => output mismatch"
      FAIL=$((FAIL + 1))
      return
    fi
  fi

  echo "[OK] $name"
  PASS=$((PASS + 1))
}

run_case "TC1 valid merge of three txt files" "$APP $TEST_DIR/result.txt $TEST_DIR/a.txt $TEST_DIR/b.txt $TEST_DIR/c.txt" 0 "$TEST_DIR/result.txt" "$TEST_DIR/expected_abc.txt"
run_case "TC2 valid merge with empty file inside" "$APP $TEST_DIR/result.txt $TEST_DIR/a.txt $TEST_DIR/empty.txt $TEST_DIR/c.txt" 0 "$TEST_DIR/result.txt" "$TEST_DIR/expected_aemptyc.txt"
run_case "TC3 invalid output extension" "$APP $TEST_DIR/result.bin $TEST_DIR/a.txt $TEST_DIR/b.txt" 1 "" ""
run_case "TC4 invalid input extension" "$APP $TEST_DIR/result.txt $TEST_DIR/a.txt $TEST_DIR/not_text.bin" 1 "" ""
run_case "TC5 missing input file" "$APP $TEST_DIR/result.txt $TEST_DIR/a.txt $TEST_DIR/missing.txt" 1 "" ""
run_case "TC6 insufficient arguments" "$APP" 1 "" ""

echo "Passed: $PASS"
echo "Failed: $FAIL"

if [ "$FAIL" -ne 0 ]; then
  exit 1
fi
