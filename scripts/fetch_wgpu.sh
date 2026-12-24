#!/usr/bin/env sh
set -eu
VERSION="$1"
BASE_URL="$2"

mkdir -p deps/_dl deps/wgpu-linux
curl -fsSL "$BASE_URL/wgpu-linux-x86_64-release.tar.gz" -o "deps/_dl/wgpu-linux.tar.gz"
tar -xzf "deps/_dl/wgpu-linux.tar.gz" -C "deps/wgpu-linux"