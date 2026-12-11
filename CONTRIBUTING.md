# Contributing

Thank you for helping improve the project.

## Before opening a change

1. Open an issue for substantial behavior or structure changes.
2. Keep the project aligned with its educational specification: MLL-00 (Ship → active Container) and a unique-key BST registry.
3. Do not silently replace the BST with AVL/Red-Black balancing or change the MLL cardinality model.
4. Do not add API keys, external services, real container data, private datasets, or personal identifiers.

## Local verification

```bash
./test.sh
```

On Windows, run:

```bat
test.bat
```

For a sanitizer build on GCC/Clang:

```bash
cmake -S . -B build-sanitized -DCMAKE_BUILD_TYPE=Debug -DPORT_ENABLE_SANITIZERS=ON
cmake --build build-sanitized --parallel 2
ctest --test-dir build-sanitized --output-on-failure
```

## Pull request expectations

- Explain the problem and the intended behavior.
- Add or update tests for changed behavior.
- Run the MLL-BST integrity audit in affected workflows.
- Update documentation and the changelog when behavior changes.
- Keep commits focused and do not commit build products, local settings, secrets, or real operational data.
