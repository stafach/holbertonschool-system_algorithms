#include "graphs.h"

/**
 * graph_add_vertex - Adds a vertex to an existing graph
 *
 * @graph: Pointer to the graph to add the vertex to
 * @str: String to store in the new vertex
 *
 * Return: Pointer to the created vertex, or NULL on failure
 */
vertex_t *graph_add_vertex(graph_t *graph, const char *str)
{
	vertex_t *new, *tail = NULL, *cur;

	if (!graph || !str)
		return (NULL);

	for (cur = graph->vertices; cur; cur = cur->next)
	{
		if (strcmp(cur->content, str) == 0)
			return (NULL);
		tail = cur;
	}

	new = malloc(sizeof(*new));
	if (!new)
		return (NULL);

	new->content = malloc(strlen(str) + 1);
	if (!new->content)
	{
		free(new);
		return (NULL);
	}
	strcpy(new->content, str);

	new->index = graph->nb_vertices;
	new->nb_edges = 0;
	new->edges = NULL;
	new->next = NULL;

	if (tail)
		tail->next = new;
	else
		graph->vertices = new;
	graph->nb_vertices++;

	return (new);
}
