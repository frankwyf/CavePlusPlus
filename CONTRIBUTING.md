# Contributing to CavePlusPlus

Thank you for your interest in contributing! | コントリビュートに感謝します！| 感谢您的贡献！

## How to Contribute | コントリビュート方法 | 如何贡献

### Reporting Bugs | バグ報告 | 报告Bug

- Use the GitHub Issues tab
- Include steps to reproduce, expected behavior, and actual behavior
- Include your OS, compiler version, and CMake version

### Suggesting Features | 機能提案 | 功能建议

- Open an issue with the "enhancement" label
- Describe the use case and proposed solution

### Pull Requests | プルリクエスト | 拉取请求

1. Fork the repo and create your branch from `main`
2. Add tests for any new functionality
3. Ensure all tests pass (`ctest --output-on-failure`)
4. Follow the existing code style
5. Write clear commit messages

## Code Style | コードスタイル | 代码风格

- C++17 standard
- `snake_case` for functions and variables
- `PascalCase` for classes
- `UPPER_CASE` for macros
- Use `#pragma once` for header guards
- Use smart pointers (`std::unique_ptr`, `std::shared_ptr`) instead of raw `new`/`delete`
- All code must be in the `cave::` namespace
- No `using namespace std;` in headers

## Build & Test | ビルド＆テスト | 构建和测试

```bash
mkdir build && cd build
cmake .. -DCAVE_BUILD_TESTS=ON -DCAVE_ENABLE_ASAN=ON
cmake --build .
ctest --output-on-failure
```

## License | ライセンス | 许可证

By contributing, you agree that your contributions will be licensed under the MIT License.
