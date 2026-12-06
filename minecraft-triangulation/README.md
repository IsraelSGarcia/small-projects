# Minecraft Triangulation

C++ utility (`minecraft-triangulation.cpp`) that calculates Minecraft stronghold `(X, Z)` coordinates by triangulating two `(X, Z, angle)` measurements from Eye of Ender throws.

## Build & Run

```bash
g++ -O2 minecraft-triangulation.cpp -o minecraft-triangulation
./minecraft-triangulation < input.txt
```
