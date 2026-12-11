# Changelog

All notable project changes are documented here.

## Unreleased

- Store container and ship weights using `double` end-to-end to avoid float precision loss in load, unload, transshipment, and reports.
- Set the educational per-container weight input limit to 30.0 tons and reject larger values before registry insertion.
- Add regression tests for decimal weight accumulation, unload precision, and over-limit weight rejection.
- Preserve small positive residual weight during unload, permanent deletion, and transshipment; tighten scale-aware aggregate audit tolerance and test 500 decimal-weight containers.
- Route macOS CI to the explicit `macos-15-intel` hosted runner to avoid relying on the capacity-constrained ARM64 `macos-latest` pool.

## 1.0.2 — 2026-12-11

- Split the application controller into focused modules for ship operations, container operations, transshipment, reporting, BST interaction, and integrity auditing.
- Centralized shared internal helpers and limits without changing the public application interface or MLL-00/BST data model.
- Updated the repository structure documentation to match the implementation.

## 1.0.1 — 2026-12-11

- Corrected the CodeQL workflow timeout declaration and added the minimum `actions: read` permission.
- Expanded `.gitignore` coverage for nested local data, credential files, environment files, and build artifacts.
- Added the pre-upload security audit and GitHub account/repository hardening guides.

## 1.0.0 — 2026-12-11

- Initial educational C++17 console project version, prepared with a public-repository checklist.
- MLL-00 parent-child structure for ships and active containers.
- Unique-key BST registry and local tracking states.
- Capacity-aware loading, unloading, and transshipment.
- Permanent deletion, ship auto-unload, reports, country recap, and integrity audit.
- Bounded input, terminal-control rejection, numeric limits, and ship-code validation.
- Self-tests, CMake build, VS Code tasks, GitHub CI, and CodeQL workflow.
