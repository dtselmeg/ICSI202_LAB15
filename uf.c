#include "DS.h"

void uf_init(WeightedUF *p_uf, int n)
{
	p_uf->N = n;
	p_uf->id = (int *) malloc(sizeof(int) * n);
	p_uf->sz = (int *) malloc(sizeof(int) * n);	
	if (p_uf->id == NULL || p_uf->sz == NULL) {
		free(p_uf->id);
		free(p_uf->sz);
		exit(EXIT_FAILURE);
	}
	int i;
	for (i = 0; i < n; i++) {
		p_uf->id[i] = i;
		p_uf->sz[i] = 1;
	}
}

int uf_connected(WeightedUF *p_uf, int p, int q)
{
	/* Энд функцийг хэрэгжүүлнэ үү */
	return uf_find(p_uf, p) == uf_find(p_uf, q);
}

int uf_find(WeightedUF *p_uf, int p)
{
	/* Энд функцийг хэрэгжүүлнэ үү */
	while (p != p_uf->id[p]) {
		p_uf->id[p] = p_uf->id[p_uf->id[p]];
		p = p_uf->id[p];
	}
	return p;
}

void uf_union(WeightedUF *p_uf, int p, int q)
{
	/* Энд функцийг хэрэгжүүлнэ үү */
	int root_p = uf_find(p_uf, p);
	int root_q = uf_find(p_uf, q);
	if (root_p == root_q)
		return;

	if (p_uf->sz[root_p] < p_uf->sz[root_q]) {
		p_uf->id[root_p] = root_q;
		p_uf->sz[root_q] += p_uf->sz[root_p];
	} else {
		p_uf->id[root_q] = root_p;
		p_uf->sz[root_p] += p_uf->sz[root_q];
	}
}
