#!/usr/bin/env bash
# Combine the host and firmware compile databases so clangd covers every file.
set -euo pipefail
cd "$(dirname "$0")/.."
jq -s 'add' build/host/compile_commands.json build/firmware/compile_commands.json \
    > build/compile_commands.json
