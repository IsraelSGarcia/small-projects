# Minecraft Triangulation

A C++ geometric utility (`minecraft-triangulation.cpp`) that determines the $(X, Z)$ coordinates of a Minecraft **Stronghold** by intersecting two Eye of Ender bearing rays measured from two distinct overworld locations.

---

## Mathematical Formulation

Given two throws at coordinates $(x_1, z_1)$ and $(x_2, z_2)$ with horizontal yaw angles $a_1, a_2$ (in degrees, as shown on the `F3` debug screen):

1. **Divergence Guard:** Rejects nearly orthogonal/impossible throws when $|a_1 - a_2| \ge 90^\circ$ (`"Impossible"`).
2. **Coordinate-System Alignment:** Negates Minecraft yaw angles ($a_i \leftarrow -a_i$) and computes line slopes with respect to the $Z$-axis:
   $$m_1 = \tan\left(\frac{a_1 \pi}{180}\right), \qquad m_2 = \tan\left(\frac{a_2 \pi}{180}\right)$$
3. **Ray Intersection:** Solves the linear system $x - x_i = m_i(z - z_i)$:
   $$z = \frac{m_1 z_1 - m_2 z_2 + x_2 - x_1}{m_1 - m_2}, \qquad x = m_1(z - z_1) + x_1$$

---

## Project Structure

```text
minecraft-triangulation/
├── minecraft-triangulation.cpp   # Ray-intersection Stronghold locator
└── input.txt                     # Sample throws (x1 z1 a1 / x2 z2 a2)
```

---

## Build & Run

```bash
g++ -O2 minecraft-triangulation.cpp -o minecraft-triangulation
./minecraft-triangulation < input.txt
```
