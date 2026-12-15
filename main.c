#include "DS.h"

int main()
{
	int n, m;
	scanf("%d%d", &n, &m);

	WeightedUF uf;
	uf_init(&uf, n * n + 2);          // Нэмэлт 2 хийсвэр оройг нэмнэ.
	// Цаашаа үргэлжүүлэн бичшнэ үү!
	// ...

	int top = n * n;
	int bottom = top + 1;
	unsigned char *open = calloc((size_t)top, sizeof *open);
	if (open == NULL) {
		free(uf.id);
		free(uf.sz);
		return EXIT_FAILURE;
	}

	int answer = -1;
	for (int i = 1; i <= m; i++) {
		int x, y;
		if (scanf("%d%d", &x, &y) != 2)
			break;
		int id = x * n + y;
		if (open[id])
			continue;
		open[id] = 1;

		if (x == 0)
			uf_union(&uf, id, top);
		if (x == n - 1)
			uf_union(&uf, id, bottom);

		if (x > 0 && open[id - n])
			uf_union(&uf, id, id - n);
		if (x < n - 1 && open[id + n])
			uf_union(&uf, id, id + n);
		if (y > 0 && open[id - 1])
			uf_union(&uf, id, id - 1);
		if (y < n - 1 && open[id + 1])
			uf_union(&uf, id, id + 1);

		if (uf_find(&uf, top) == uf_find(&uf, bottom)) {
			answer = i;
			break;
		}
	}
	printf("%d\n", answer);
	free(open);
	free(uf.id);
	free(uf.sz);

	return 0;
}
