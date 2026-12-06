#include <stdlib.h>
#include "graphs.h"

/**
 * bfs_run - Runs the breadth-first traversal using a queue
 *
 * @start: Starting vertex
 * @queue: Array used as a queue of vertices (nb_vertices slots)
 * @depths: Depth of each queued vertex (same indexes as @queue)
 * @visited: Array of flags, indexed by vertex index
 * @action: Function to call for each visited vertex
 *
 * Return: The biggest vertex depth
 */
static size_t bfs_run(const vertex_t *start, const vertex_t **queue,
		      size_t *depths, char *visited,
		      void (*action)(const vertex_t *v, size_t depth))
{
	size_t head = 0, tail = 0, max_depth = 0;
	const vertex_t *v;
	const edge_t *e;

	queue[tail] = start;
	depths[tail++] = 0;
	visited[start->index] = 1;

	while (head < tail)
	{
		v = queue[head];
		action(v, depths[head]);
		if (depths[head] > max_depth)
			max_depth = depths[head];
		for (e = v->edges; e; e = e->next)
		{
			if (!e->dest || visited[e->dest->index])
				continue;
			visited[e->dest->index] = 1;
			queue[tail] = e->dest;
			depths[tail++] = depths[head] + 1;
		}
		head++;
	}

	return (max_depth);
}

/**
 * breadth_first_traverse - Goes through a graph using the
 * breadth-first algorithm
 *
 * @graph: Pointer to the graph to traverse
 * @action: Function to call for each visited vertex
 *
 * Return: The biggest vertex depth, or 0 on failure
 */
size_t breadth_first_traverse(const graph_t *graph,
			      void (*action)(const vertex_t *v, size_t depth))
{
	const vertex_t **queue;
	size_t *depths, max_depth;
	char *visited;

	if (!graph || !graph->vertices || !action || !graph->nb_vertices)
		return (0);

	queue = malloc(graph->nb_vertices * sizeof(*queue));
	depths = malloc(graph->nb_vertices * sizeof(*depths));
	visited = calloc(graph->nb_vertices, sizeof(*visited));
	if (!queue || !depths || !visited)
	{
		free(queue);
		free(depths);
		free(visited);
		return (0);
	}

	max_depth = bfs_run(graph->vertices, queue, depths, visited, action);

	free(queue);
	free(depths);
	free(visited);
	return (max_depth);
}
