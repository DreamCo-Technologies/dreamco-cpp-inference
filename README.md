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
