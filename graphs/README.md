# C - Graphs

Implementation of a graph data structure in C, using an adjacency linked list.

## Data structures

All structures are defined in `graphs.h`:

* `edge_type_t` - type of connection between two vertices (`UNIDIRECTIONAL` or `BIDIRECTIONAL`)
* `edge_t` - node in the linked list of edges of a vertex
* `vertex_t` - node in the linked list of vertices of the graph
* `graph_t` - the graph itself (number of vertices and head of the vertices list)

## Tasks

| File | Description |
| --- | --- |
| `0-graph_create.c` | `graph_t *graph_create(void);` - allocates and initializes an empty graph. Returns a pointer to it, or `NULL` on failure. |
| `1-graph_add_vertex.c` | `vertex_t *graph_add_vertex(graph_t *graph, const char *str);` - adds a vertex storing a copy of `str` at the end of the vertices list. Returns a pointer to the new vertex, or `NULL` on failure or if `str` is already in the graph. |
| `2-graph_add_edge.c` | `int graph_add_edge(graph_t *graph, const char *src, const char *dest, edge_type_t type);` - adds an edge from `src` to `dest` (and from `dest` to `src` if `type` is `BIDIRECTIONAL`). Returns `1` on success, or `0` on failure (no edge created, no leak). |
| `3-graph_delete.c` | `void graph_delete(graph_t *graph);` - frees all the vertices, their content and edges, and the graph itself. |
| `4-depth_first.c` | `size_t depth_first_traverse(const graph_t *graph, void (*action)(const vertex_t *v, size_t depth));` - traverses the graph depth-first from its first vertex, calling `action` on each visited vertex. Returns the biggest depth, or `0` on failure. |
| `5-breadth_first.c` | `size_t breadth_first_traverse(const graph_t *graph, void (*action)(const vertex_t *v, size_t depth));` - traverses the graph breadth-first from its first vertex, calling `action` on each visited vertex. Returns the biggest depth, or `0` on failure. |

## Compilation

```
gcc -Wall -Wextra -Werror -pedantic 0-main.c 0-graph_create.c -o 0-graph_create
```

Compiled on Ubuntu 20.04 LTS with `gcc 9.4.0`.
