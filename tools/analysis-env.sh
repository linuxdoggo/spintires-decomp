root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
export JAVA_HOME="$root/.tools/jdk"
export GHIDRA_INSTALL_DIR="$root/.tools/ghidra/ghidra_12.2_PUBLIC"
export PATH="$JAVA_HOME/bin:$root/.tools/node/bin:$root/.tools/rea/node_modules/.bin:$PATH"
export REA_ANALYSIS_PROVIDER=ghidra
export GHIDRA_HEADLESS_MAXMEM=5G
export REA_GHIDRA_STARTUP_TIMEOUT_MS=1800000
