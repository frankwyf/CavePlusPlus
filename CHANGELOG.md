# Changelog | 変更履歴 | 更新日志

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [2.0.0] - 2024

### Changed - 変更 - 变更
- Complete rewrite in modern C++17
- Replaced raw pointers with `std::unique_ptr` (zero memory leaks)
- Replaced 3-level raw pointer grid with `std::vector<Location>`
- Proper namespace isolation (`cave::`)
- Replaced custom test with comprehensive unit test suite
- BFS-based explosion algorithm (fixes edge cases)
- Cross-platform CI/CD (Linux, Windows, macOS)
- Trilingual documentation (EN/JA/ZH)

### Added - 追加 - 新增
- `Direction` enum and utilities
- Configurable error output stream for testability
- Move semantics support
- AddressSanitizer CI job
- Header-only test framework
- Full deep copy via `Location` copy constructor

### Removed - 削除 - 移除
- Raw `new`/`delete` memory management
- `using namespace std` in headers
- Platform-specific `dirent.h` compatibility code
- Submission/grading code

## [1.0.0] - Original

- Initial implementation as educational assignment
