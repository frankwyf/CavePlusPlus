# CavePlusPlus ???

[![CI](https://github.com/user/CavePlusPlus/actions/workflows/ci.yml/badge.svg)](https://github.com/user/CavePlusPlus/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)

A terminal-based cave adventure game engine written in modern C++17.  
Explore a grid-based cave, place items, throw objects, and trigger chain explosions.

**ターミナルベースの洞窟アドベンチャーゲームエンジン**（モダンC++17）。  
グリッドベースの洞窟を探索し、アイテムを配置し、物を投げ、連鎖爆発を起こそう。

**基于终端的洞穴冒险游戏引擎**，使用现代C++17编写。  
在网格地图中探索洞穴、放置物品、投掷物体、触发连锁爆炸。

---

## Features | 機能 | 功能

- ??? Grid-based cave with configurable dimensions
- ?? 4-direction movement (north/south/east/west)
- ?? Place items: coin, mushroom, bomb
- ?? Throw items to adjacent locations
- ?? Chain explosion propagation (BFS algorithm)
- ?? Full deep-copy support for Cave objects
- ? Comprehensive test suite
- ?? Cross-platform CI/CD (Linux, Windows, macOS)

---

## Build | ビルド | 构建

### Prerequisites | 前提条件 | 前置条件

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.16+

### Build Steps | ビルド手順 | 构建步骤

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

### Run | 実行 | 运行

```bash
./CavePlusPlus          # Interactive mode (8×8 cave)
./CavePlusPlus 12 10   # Custom cave size (12×10)
```

### Run Tests | テスト実行 | 运行测试

```bash
cd build
ctest --output-on-failure
```

Or run specific test groups:

```bash
./cave_tests move
./cave_tests explode
./cave_tests deepcopy
```

---

## Commands | コマンド | 命令

| Command | Description | 説明 | 描述 |
|---------|-------------|------|------|
| `move <dir>` | Move player | プレイヤー移動 | 移动玩家 |
| `place <item>` | Place item at current location | アイテム配置 | 放置物品 |
| `throw <item> <dir>` | Throw item to adjacent cell | アイテム投擲 | 投掷物品 |
| `explode` | Trigger chain explosion | 連鎖爆発 | 触发连锁爆炸 |
| `exit` | Quit | 終了 | 退出 |

**Directions:** `north` `south` `east` `west`  
**Items:** `coin` `mushroom` `bomb`

---

## Map Legend | マップ凡例 | 地图图例

| Symbol | Meaning | 意味 | 含义 |
|--------|---------|------|------|
| `X` | Wall/Rock (blocking) | 壁/岩（通行不可） | 墙壁/岩石（阻挡） |
| `\|` | Player (empty location) | プレイヤー（空） | 玩家（空位置） |
| `L` | Player (with items) | プレイヤー（アイテム有） | 玩家（有物品） |
| `_` | Items on ground | 地面のアイテム | 地面物品 |
| `.` | Empty location | 空の場所 | 空位置 |

---

## Architecture | アーキテクチャ | 架构

```
include/cave/
├── thing.h          # Base entity class
├── items.h          # Rock, Coin, Mushroom, Bomb
├── location.h       # Grid cell
├── direction.h      # Cardinal directions
├── player.h         # Player character
├── cave.h           # Cave world
├── commands.h       # Command pattern (Move, Place, Throw, Explode)
└── cave_engine.h    # Umbrella header

src/
├── main.cpp         # Entry point
├── cave.cpp         # Cave implementation
├── location.cpp     # Location display logic
├── player.cpp       # Player position management
├── move_command.cpp
├── place_command.cpp
├── throw_command.cpp
└── explode_command.cpp

tests/
├── test_framework.h # Minimal header-only test framework
├── test_main.cpp
├── test_location.cpp
├── test_cave.cpp
├── test_move.cpp
├── test_place.cpp
├── test_throw.cpp
├── test_explode.cpp
└── test_deep_copy.cpp
```

---

## Design Decisions | 設計方針 | 设计决策

- **Modern C++17**: Smart pointers (`unique_ptr`), `std::vector`, structured bindings
- **No raw `new/delete`**: Zero memory leaks by design
- **Command Pattern**: Extensible command system via polymorphism
- **BFS Explosion**: Correct chain-reaction propagation using breadth-first search
- **Header-only tests**: Zero external dependencies for testing
- **Namespace isolation**: All code in `cave::` namespace

---

## Contributing | コントリビュート | 贡献

Contributions are welcome! Please:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

Please ensure all tests pass before submitting.

---

## License | ライセンス | 许可证

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
