#include "graphs.h"

/**
 * graph_delete - Completely deletes a graph
 *
 * @graph: Pointer to the graph to delete
 */
void graph_delete(graph_t *graph)
{
	vertex_t *v, *v_next;
	edge_t *e, *e_next;

	if (!graph)
		return;

	for (v = graph->vertices; v; v = v_next)
	{
		v_next = v->next;
		for (e = v->edges; e; e = e_next)
		{
			e_next = e->next;
			free(e);
		}
		free(v->content);
		free(v);
	}
	free(graph);
}
