# Changelog

All notable project changes are documented here.

## Unreleased

- Add the MIT License with SPDX identifier MIT and retain project attribution through the GitHub owner username rather than a full personal name.
- Add dedicated VS Code tasks and debugger configurations for MSVC multi-config output and MinGW/GDB.
- Align README and security/validation/publication documentation with the latest successful GitHub Actions runs.
- Document the local Git history redaction procedure for old author/committer metadata; historical refs still require a coordinated rewrite and GitHub Support follow-up.

- Store container and ship weights using `double` end-to-end to avoid float precision loss in load, unload, transshipment, and reports.
- Set the educational per-container weight input limit to 30.0 tons and reject larger values before registry insertion.
- Add regression tests for decimal weight accumulation, unload precision, and over-limit weight rejection.
- Preserve small positive residual weight during unload, permanent deletion, and transshipment; tighten scale-aware aggregate audit tolerance and test 500 decimal-weight containers.
- Route macOS CI to the explicit `macos-15-intel` hosted runner to avoid relying on the capacity-constrained ARM64 `macos-latest` pool.
- Normalize owner and country grouping keys for ASCII case and repeated whitespace while preserving the first clean display label.
- Add the MLL `deleteKapal` primitive; it removes only empty Parent nodes and keeps list endpoints consistent.
- Validate container size before requesting weight and owner; unsupported sizes are rejected immediately.
- Separate menu 5 local registry tracking from menu 15, which now displays only the external Tracktainer/COSCO reference.
- Show an explicit no-active-cargo message in the ship-weight report.
- Add regression tests for Parent deletion, report grouping, menu separation, and early size validation.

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
