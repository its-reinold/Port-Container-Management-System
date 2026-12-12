# Changelog

All notable project changes are documented here.

## Unreleased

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
- Add full MLL ownership preflight before load, unload, and permanent container deletion; validate the affected ship's TEU and weight against every active Child before mutation.
- Recompute Parent aggregates from remaining Child nodes after unload/permanent deletion and snap an empty ship to exact TEU 0 and weight 0.0.
- Recompute ship TEU and weight aggregates from the Child traversal after load, unload, permanent deletion, and transshipment (including rollback), eliminating incremental floating-point residue and keeping empty ships at exact zero.
- Exclude ships that fail ownership or aggregate validation from heaviest-ship reports, country recaps, and MLL aggregate statistics while preserving the BST-based owner report.
- Add application-flow regression tests for load/unload/permanent-delete aggregate mismatch rejection, atomic state preservation, recovery, zero-snap reload, and ownerShip/ownerList/Child-cycle preflight.
- Prevent reuse of deleted ship codes while any BST container record still references the code as its active or last ship; add application-flow regressions for historical-code reuse, menu 5 tracking, menu 10 BST operations, and full-destination transshipment rejection.
- Synchronize unload/recompute documentation, document historical ship-code reservation, register the new self-test coverage, and repair the M-25 Markdown table row.
- PR #11: add full MLL Parent/Child ownership verification and atomic ownership preflight for transshipment and ship auto-unload; consolidate BST diagnostics into a post-order metrics pass with mutation invalidation.
- PR #12: populate the thread-local BST diagnostics cache on accessor misses and test sequential accessors, insert/delete/clear invalidation, and ListKapal endpoint corruption.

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
