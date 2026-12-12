# Operations

## Purpose
Portable CPU inference primitives and model-input validation for DreamCo specialist workloads.

## Local validation
Run the C++17 build and tests:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Runtime and safety boundaries
- This repository is a domain specialist, not the central Buddy orchestrator.
- Buddy discovers capabilities from `.dreamco/capability.json` and the repository contract; discovery must not execute repository code.
- No credentials are required for local development or CI.
- CI is validation-only. It must not deploy, publish, operate hardware, or launch model training.
- Hardware, GPU, production cloud, and external API integrations remain disabled until separately configured and tested.
- Model weights are not loaded or downloaded by the current CPU tensor primitives.
- Changes to public capability contracts require tests and a versioned manifest update.

## Release checklist
1. All required CI checks pass on the exact pull-request head.
2. Domain owner reviews safety assumptions and API compatibility.
3. A tagged version is created only after review.
4. The central Dreamcobots registry is updated to the reviewed immutable commit SHA.

## Buddy capability manifest
`.dreamco/capability.json` describes the implemented local CPU primitives and model metadata/signature validation. It does not claim model loading, GPU acceleration, external provider access, an executable Buddy dispatch adapter, or production readiness.
