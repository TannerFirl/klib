/* Minimal, deterministic before/after benchmark harness for the kputw()
 * optimization (see commit "Optimize kputw() integer-to-string conversion
 * with two-digit lookup table"). This file is intentionally identical in
 * the "before" and "after" trees so that only kstring.h's kputw()
 * implementation differs between measurements.
 *
 * Prints exactly one machine-parseable line: PERF_TIME_SEC=<seconds>
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "kstring.h"

#define N 20000000

int main(void)
{
	int i;
	struct timespec t0, t1;
	kstring_t s;
	s.l = s.m = 0; s.s = 0;

	srand48(11);

	clock_gettime(CLOCK_MONOTONIC, &t0);
	for (i = 0; i < N; ++i) {
		int x = (int)lrand48();
		s.l = 0;
		kputw(x, &s);
	}
	clock_gettime(CLOCK_MONOTONIC, &t1);

	double secs = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;
	printf("PERF_TIME_SEC=%f\n", secs);

	free(s.s);
	return 0;
}
