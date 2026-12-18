#!/bin/sh
set -eu
export BEE_SRC="$PWD"
BEE_OUT=$(mktemp -d)
export BEE_OUT
trap 'rm -rf "$BEE_OUT"' EXIT
sh bee/reference/build-reference
od -An -w32 -N32 -tx1 /dev/urandom | tr -d ' ' | sh bee/reference/build-unit "$1"
cd "$BEE_OUT"
od -An -w32 -N32 -tx1 /dev/urandom | tr -d ' ' | ./generate "$1" 2048 cases
./reference "$1" cases expected
./driver cases actual
cmp expected actual
echo "PASS $1"
