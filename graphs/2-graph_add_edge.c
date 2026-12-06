#include <stdlib.h>
#include <string.h>
#include "graphs.h"

/**
 * find_vertex - Finds the vertex storing a given string
 *
 * @graph: Pointer to the graph to search in
 * @str: String identifying the vertex
 *
 * Return: Pointer to the vertex, or NULL if not found
 */
static vertex_t *find_vertex(graph_t *graph, const char *str)
{
	vertex_t *v;

	for (v = graph->vertices; v; v = v->next)
		if (strcmp(v->content, str) == 0)
			return (v);
	return (NULL);
}

/**
 * link_edge - Appends an edge at the end of a vertex's edges list
 *
 * @vertex: Vertex to add the edge to
 * @edge: Edge to append
 */
static void link_edge(vertex_t *vertex, edge_t *edge)
{
	edge_t *tail;

	if (!vertex->edges)
		vertex->edges = edge;
	else
	{
		for (tail = vertex->edges; tail->next; tail = tail->next)
			;
		tail->next = edge;
	}
	vertex->nb_edges++;
}

/**
 * graph_add_edge - Adds an edge between two vertices of a graph
 *
 * @graph: Pointer to the graph to add the edge to
 * @src: String identifying the vertex to make the connection from
 * @dest: String identifying the vertex to connect to
 * @type: Type of edge (UNIDIRECTIONAL or BIDIRECTIONAL)
 *
 * Return: 1 on success, 0 on failure
 */
int graph_add_edge(graph_t *graph, const char *src, const char *dest,
		   edge_type_t type)
{
	vertex_t *v_src, *v_dest;
	edge_t *e_src, *e_dest = NULL;

	if (!graph || !src || !dest ||
	    (type != UNIDIRECTIONAL && type != BIDIRECTIONAL))
		return (0);

	v_src = find_vertex(graph, src);
	v_dest = find_vertex(graph, dest);
	if (!v_src || !v_dest)
		return (0);

	e_src = malloc(sizeof(*e_src));
	if (!e_src)
		return (0);
	if (type == BIDIRECTIONAL)
	{
		e_dest = malloc(sizeof(*e_dest));
		if (!e_dest)
		{
			free(e_src);
			return (0);
		}
	}

	e_src->dest = v_dest;
	e_src->next = NULL;
	link_edge(v_src, e_src);
	if (e_dest)
	{
		e_dest->dest = v_src;
		e_dest->next = NULL;
		link_edge(v_dest, e_dest);
	}

	return (1);
}
