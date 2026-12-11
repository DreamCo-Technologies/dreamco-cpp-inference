# dreamco-cpp-inference

C++ application development, AI model inference and serving, CUDA integrations, and model optimization for the DreamCo engineering network.

## Working vertical slice

This repository provides a C++17 model-manifest validator for immutable model revisions, license identifiers, artifact SHA-256 digests, context and memory budgets, and download approval. It also verifies HMAC-SHA256 signatures over canonical BuddyEnvelope payload bytes.

The module validates local inference metadata only. It does not load model weights, execute kernels, download artifacts, or access CUDA devices.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```


## Bounded CPU tensor primitives

The C++17 library now includes:
- ReLU with finite-value and element-count validation.
- Numerically stable softmax using max-subtraction and double-precision normalization.
- Matrix multiplication with checked dimensions, bounded tensor sizes, finite inputs, and float-overflow rejection.

These are CPU-side primitives, not a complete model loader or serving engine. CUDA, GPU execution, weight downloads, and external side effects remain disabled. The tests cover normal outputs, invalid dimensions, non-finite inputs, and numeric overflow.
