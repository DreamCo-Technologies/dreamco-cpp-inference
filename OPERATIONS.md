# Operations

## Purpose
Portable CPU inference primitives and model input validation.

## Local validation
Run the language toolchain's standard test command:
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure.

## Runtime and safety boundaries
- This repository is a domain specialist, not the central Buddy orchestrator.
- Buddy should discover capabilities from `dreamco-repo.json` and call a reviewed adapter.
- No credentials are required for local development or CI.
- CI is validation-only. It must not deploy, publish, operate hardware, or launch model training.
- Hardware, GPU, production cloud, and external API integrations remain disabled until explicitly configured and tested.
- Changes to public capability contracts require tests and a versioned manifest update.

## Release checklist
1. All CI checks pass on the pull request.
2. Domain owner reviews safety assumptions and API compatibility.
3. A tagged version is created only after review.
4. The central Dreamcobots registry is updated to the reviewed commit SHA.


## Buddy capability manifest

`.dreamco/capability.json` lists the local CPU primitive entrypoint and supported operation labels. It does not claim model loading, GPU acceleration, external provider access, or central Buddy dispatch; the integration contract remains pending.
