/* */

/*
 * Copyright (c) 2026 David Gwynne <david@gwynne.id.au>
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "wslv_profiler.h"

#define EVENT_BITS	12
#define EVENT_COUNT	(1U << EVENT_BITS)
#define EVENT_MASK	(EVENT_COUNT - 1)

struct trace_evt {
	uint64_t	 ts;
	const char	*name;
	int		 ph;
};

struct stuff {
	FILE		*fp;
	uint64_t	 ts;
	pid_t		 pid;
	pid_t		 tid;
	const char	*sep;
};

static struct stuff stuff;

static uint64_t
wslv_profile_ts(void)
{
	struct timespec ts;
	uint64_t rv;  

	if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1)
		abort();

	rv = (uint64_t)ts.tv_sec * 1000000000ULL;
	rv += (uint64_t)ts.tv_nsec;

	return (rv);
}

int
wslv_profile_init(const char *fname)
{
	FILE *fp;

	fp = fopen(fname, "w");
	if (fp == NULL)
		return (-1);

	stuff.fp = fp;
	stuff.pid = getpid();
	stuff.tid = getthrid();
	stuff.ts = wslv_profile_ts();
	stuff.sep = "\n";

	fprintf(stuff.fp, "{" "\n"
	    "\"displayTimeUnit\": \"ns\"," "\n"
	    "\"traceEvents\": [" "\n");

	return (0);
}

void
wslv_profile_evt(int evt, const char *str)
{
	FILE *fp = stuff.fp;
	uint64_t delta;

	if (fp == NULL)
		return;

	if (str == NULL)
		return;

	delta = wslv_profile_ts() - stuff.ts;

	fprintf(fp, "%s{\"name\":\"%s\",\"ph\":\"%c\","
	    "\"ts\":%llu.%03llu,\"pid\":%d,\"tid\":%d}", stuff.sep,
	    str, evt, delta / 1000ULL, delta % 1000ULL,
	    stuff.pid, stuff.tid);
	fflush(fp);

	stuff.sep = ",\n";
}
