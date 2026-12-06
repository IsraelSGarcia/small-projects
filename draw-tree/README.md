# Draw Tree

A C / C++ Binary Search Tree (**ABP** — *Árvore Binária de Pesquisa*) implementation (`abp.h`, `abp.cpp`, `main.cpp`) paired with a recursive horizontal ASCII tree renderer (`draw_tree`) that dynamically computes subtree widths to align branch connectors (`___`, `/`, `\`) cleanly across arbitrary tree depths.

---

## Features & Data Structures

- **Tree Management (`abp.h` / `abp.cpp`):**
  - `criaArvore()` / `criaNo(int chave)` — Dynamic allocation of tree and node structs.
  - `insereNo(abp* arv, no* novo)` — Iterative BST insertion maintaining `<` on left and `>=` on right.
  - `carregaNo(abp* arv, char* nomeArquivo)` — Reads integer keys sequentially from `entrada.txt` and builds the BST.
- **ASCII Visualization (`draw_tree`):**
  - Recursively renders balanced branch spans proportional to node digit length and child subtree widths, producing diagrams such as `saida.txt`:

```text
                                          ________________________________________________42________________________
                                         /                                                                          \
      _________________________________17________________________                                              ______58____________________________________
     /                                                           \                                            /                                            \
    3_______________                                        ______29____________                      ______53                            __________________76_____________________
```

---

## Project Structure

```text
draw-tree/
├── abp.h        # Public BST API and node/tree typedef declarations
├── abp.cpp      # BST operations, file loader, and recursive ASCII tree renderer
├── main.cpp     # Entry point loading entrada.txt and printing draw_tree()
├── entrada.txt  # Sample integer dataset
└── saida.txt    # Rendered ASCII BST output for entrada.txt
```

---

## Build & Run

```bash
g++ -O2 main.cpp abp.cpp -o main
./main
```
