# AI Snake

VGP230 2D Games project. One C++/raylib board demonstrates weighted hot zones, Dijkstra and A*. The snake follows the path, rather than taking arrow-key input. No sound, image, class starter or third-party source files are bundled.

## Gameplay demo

![AI Snake gameplay: Dijkstra and A* follow the route to the fruit](gameplay.gif)

Both runs reach the fruit on the same board at a total cost of 13. In this recording, Dijkstra visits 71 cells and A* visits 26.

## Try it

1. Press **D** or click **Dijkstra**. Blue dots show the searched cells, the gold route appears one segment at a time, and the snake follows it to the fruit.
2. Press **A** or click **A***. This starts the snake from the same cell on the same board with the same fruit. Compare the route cost and the number of visited cells. Equal-cost paths can look different.
3. Click another cell to move the fruit, press **R** to reset the snake, or **N** to cycle through three preset boards.

## Three tasks

- **Hot zones:** three peaks per board. Each radius is 2–5 grid steps using four-way distance. A normal tile costs 1. Weights rise toward each peak, with the higher weight kept if zones overlap. Warm colours show higher costs and gold rings mark peaks.
- **Dijkstra:** expand the lowest total cost so far, `gCost`. Each move adds the cost of the tile entered, not the tile left.
- **A*:** expand the lowest `gCost + hCost`. Here `hCost` is Manhattan distance to the fruit, a lower bound because every move costs at least 1. Both algorithms should find the same minimum total cost when a path exists.

This is a one-fruit pathfinding demo, not an endless survival mode. The snake grows when it reaches the fruit. The starting body is treated as blocked, and the board has solid edges so the four-way heuristic matches the movement rules.

## Build on Windows

Use Visual Studio with the C++ desktop workload, CMake and vcpkg. Run these in PowerShell, replacing the example path with your vcpkg folder:

```powershell
$env:VCPKG_ROOT = "C:\path\to\vcpkg"
& "$env:VCPKG_ROOT\vcpkg.exe" install raylib:x64-windows
cmake -S . -B build -A x64 "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
.\build\Release\AISnake.exe
```

If raylib is already installed for CMake, configure with `cmake -S . -B build` and build normally.

## Test the algorithms without raylib

```sh
cmake -S . -B build-tests -DBUILD_GAME=OFF
cmake --build build-tests
ctest --test-dir build-tests -C Debug --output-on-failure
```

The tests compare both search methods with an independent cost calculation on 80 reproducible boards, plus fixed cases for an unreachable fruit, a fruit already at the head, body blocking, and a hot zone that changes the chosen route.

- `Pathfinding.h/.cpp`: board weights, the search and path reconstruction.
- `main.cpp`: raylib interface, path animation and snake movement.
