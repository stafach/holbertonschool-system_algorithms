#include "graphs.h"

/**
 * dfs_visit - Recursively visits a vertex and its unvisited neighbours
 *
 * @v: Vertex to visit
 * @visited: Array of flags, indexed by vertex index
 * @depth: Depth of @v from the starting vertex
 * @action: Function to call for each visited vertex
 *
 * Return: The biggest depth reached from @v
 */
static size_t dfs_visit(const vertex_t *v, char *visited, size_t depth,
			void (*action)(const vertex_t *v, size_t depth))
{
	const edge_t *e;
	size_t max_depth = depth, sub_depth;

	visited[v->index] = 1;
	action(v, depth);

	for (e = v->edges; e; e = e->next)
	{
		if (!e->dest || visited[e->dest->index])
			continue;
		sub_depth = dfs_visit(e->dest, visited, depth + 1, action);
		if (sub_depth > max_depth)
			max_depth = sub_depth;
	}

	return (max_depth);
}

/**
 * depth_first_traverse - Goes through a graph using the depth-first algorithm
 *
 * @graph: Pointer to the graph to traverse
 * @action: Function to call for each visited vertex
 *
 * Return: The biggest vertex depth, or 0 on failure
 */
size_t depth_first_traverse(const graph_t *graph,
			    void (*action)(const vertex_t *v, size_t depth))
{
	char *visited;
	size_t max_depth;

	if (!graph || !graph->vertices || !action || !graph->nb_vertices)
		return (0);

	visited = calloc(graph->nb_vertices, sizeof(*visited));
	if (!visited)
		return (0);

	max_depth = dfs_visit(graph->vertices, visited, 0, action);

	free(visited);
	return (max_depth);
}
