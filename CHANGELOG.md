# Changelog

All notable changes to this project are documented here. The format is based
on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

The library and the CLI are versioned independently
(`MAJOR.MINOR.PATCH`, see [Versioning](README.md#versioning)) and released
under separate tags (`lib-v*`, `cli-v*`). Entries below note which component
they affect; the release procedure is in [RELEASING.md](RELEASING.md).

The graphical front-ends (**GUI**) have no version or tag of their own: they are
opt-in builds from source and are not part of the published packages.

## [Unreleased]

## [0.2.0] - 2026-12-24

Released as `lib-v0.2.0` and `cli-v0.2.0`.

### Added

- **Library** — `Statement::PrepareNext()` walks a batch one statement at a
  time, skipping comments and empty statements.
- **Library** — the `QueryResult` model and the `CsvWriter` / `JsonWriter`
  serializers, previously internal to the CLI.
- **Library** — `Connection::InTransaction()`, `IsCompleteStatement()`, and
  `QuoteIdentifier()`.
- **GUI** — a GTK4/gtkmm application for Linux
  (`-DSQLITE_MANAGER_BUILD_GUI=ON`): browse the schema, open tables and views
  in tabs, run SQL, edit cells, rows and columns inside an explicit
  transaction, and export a result to CSV or JSON.
- **GUI** — a native Windows application built on WTL (the `windows-wtl`
  preset) with the same set of features.
- **GUI** — a toolkit-free core shared by both: database session, row and
  schema editing, and a CSV importer (not yet available in either
  application).
- **Tooling** — `SQLITE_MANAGER_BUILD_TOOLS` option (default: on only for a
  top-level build) so an embedding project builds just the library and
  SQLite, without the CLI, GUIs, tests or their dependencies.
- **Tooling** — golden-file functional tests for the CLI, a coverage report, a
  demo database, and CI builds of both GUIs.

### Changed

- **Library** — `Statement::Prepare()` accepts trailing comments and empty
  statements after the first statement instead of failing with `kMisuse`.
- **Library** — a `Transaction` deactivates when a failed `COMMIT` made SQLite
  roll the transaction back itself. If the transaction is still open, the
  guard stays active as before, so the caller can retry or roll back.
- **CLI** — with `--batch`, piped or redirected input the shell now exits with
  1 if any statement or dot command failed. An interactive session still
  exits with 0.
- **CLI** — JSON output writes blobs as lowercase hex strings and infinite
  numbers as `null`; both used to produce invalid JSON.

### Fixed

- **CLI** — a batch such as `SELECT 1; SELECT 2;` prints the result of every
  query instead of just `OK`.
- **CLI** — triggers and semicolons inside string literals no longer split a
  statement in the shell and in `.read`.
- **CLI** — table output stays aligned for Cyrillic and other multi-byte text,
  and control characters in values are escaped.

## [0.1.0] - 2026-08-17

First release of the library (`lib-v0.1.0`) and the CLI (`cli-v0.1.0`).

### Added

- **Library** — RAII wrappers `Connection`, `Statement`, and `Transaction`
  over the SQLite C API; move-only, with automatic `close`/`finalize`.
- **Library** — a typed `Result<T>` / `Status` error model mapping SQLite
  result codes to an `ErrorCode` enum, checked against `sqlite3.h` at compile
  time.
- **Library** — `Connection::LastInsertRowId()`, `Connection::Changes()`, and
  `Connection::BusyTimeout()`.
- **Library** — bind statement parameters by name (`:name`) in addition to by
  position, and `Statement::ColumnType()` reporting the SQLite column type.
- **CLI** — `sqlite-manager` shell: run a single statement or an interactive
  REPL with multi-line SQL.
- **CLI** — query output formats via `--format table|csv|json`; JSON preserves
  SQLite types (numbers unquoted, `NULL` as `null`).
- **CLI** — dot commands `.help`, `.tables`, `.schema [TABLE]`, and
  `.read FILE`.
- **CLI** — interactive command history persisted to
  `~/.sqlite_manager_history` across sessions.
- **CLI** — `.deb` packaging with a man page, and a CMake `uninstall` target.
- **Tooling** — CI (debug/release), an ASan/UBSan sanitizers pipeline, a
  clang-tidy lint pipeline with a matching `lint` target, and a `.clang-format`
  config applied across the codebase.

[Unreleased]: https://github.com/vetalguru/sqlite_manager/compare/lib-v0.2.0...master
[0.2.0]: https://github.com/vetalguru/sqlite_manager/compare/lib-v0.1.0...lib-v0.2.0
[0.1.0]: https://github.com/vetalguru/sqlite_manager/releases/tag/lib-v0.1.0
