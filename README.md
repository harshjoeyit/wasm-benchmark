# WASM prototype and benchmarking

This project demonstrates prime number sieve in C++, compiled to both native and WebAssembly (WASM).

## Files

- `prime.cpp`: C++ implementation of the Sieve of Eratosthenes.
- `prime_native`: Native compiled binary.
- `prime.js`, `prime.wasm`: WebAssembly build and web demo.
- `prime.html`: For benchmarking comparison b/w JS and C++ WASM binary

## Usage

### Native

Compile for native execution:

```sh
g++ -O3 -o prime_native prime.cpp
./prime_native
```

### WebAssembly

To build for WebAssembly (requires [Emscripten](https://emscripten.org/)):

Installation
```sh
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
```

Compile to WASM
```sh
emcc -O3 prime.cpp -o prime.html -s EXPORTED_FUNCTIONS="['_countPrimes']" -s ALLOW_MEMORY_GROWTH=1
```
Then open `prime.html` in your browser.

---
