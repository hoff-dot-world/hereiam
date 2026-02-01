/* Copyright (c) 2026 hoff.industries.

Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its contributors may be used to endorse or promote products derived from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <time.h>
#include <math.h>

typedef enum {
	CLOWN_TO_THE_LEFT_OF_ME,
	JOKER_TO_THE_RIGHT,
	HERE_I_AM,
	YOU,
} what_am_i_e;

const char *print_lookup[] = {
	[CLOWN_TO_THE_LEFT_OF_ME] = "🤡",
	[JOKER_TO_THE_RIGHT] = "😜",
	[HERE_I_AM] = "👱🏻",
	[YOU] = "👩🏻"
};

what_am_i_e *generator(int len) {
	what_am_i_e *game = malloc(sizeof(what_am_i_e) * len);
	if (game == NULL) return NULL;

	int num_jokers = (rand() % (len - 2));
	int num_clowns = len - 2 - num_jokers;

	for (int i = 0; i < num_clowns; i++) {
		game[i] = CLOWN_TO_THE_LEFT_OF_ME;
	}

	for (int i = 0; i < num_jokers; i++) {
		game[num_clowns + 2 + i] = JOKER_TO_THE_RIGHT;
	}

	game[num_clowns] = HERE_I_AM;
	game[num_clowns + 1] = YOU;
	return game;
}

void printer(what_am_i_e *game, int len, int *steps, int stepidx) {
	int rows = sqrt(len);
	printf("[ ");

	for (int i = 0; i < len; i++) {

		if (i != 0 && i % rows == 0) {
			printf("]\n[ ");
		}

		if (i == steps[stepidx]) {
			printf("🔍 ");
			continue;
		}

		printf("%s ", print_lookup[game[i]]);
		fflush(stdout);
	}

	printf("]\n");
}

int search(what_am_i_e *game, int len, int *steps, int *steplen) {

	int i = 0;
	int j = len - 1;
	int mid;

	*steplen = 0;

	while (i < j) {
		mid = (j + i) / 2;

		steps[*steplen] = mid;
		*steplen += 1;

		if (game[mid] == HERE_I_AM) {
			return mid;
		} else if (game[mid] == YOU) {
			return mid - 1;
		} else if (game[mid] == CLOWN_TO_THE_LEFT_OF_ME) {
			i = mid + 1;
		} else {
			j = mid - 1;
		}
	}

	return -1;
}

int main(int argc, char **argv) {
	int len;

	if (argc < 2) {
		len = 100; // default len
	} else if (!(len = strtol(argv[1], NULL, 10)) || len < 3) {
		fprintf(stderr, "Invalid input number. Must satisfy x > 2.\n");
		return 1;
	}

	srand(time(NULL));

	int steplen;

	int *steps = malloc(sizeof(int) * len);
	if (steps == NULL) {
		fprintf(stderr, "RAN OUT OF MEMORY ALLOCATING HISTORY\n");
		return 2;
	}

	what_am_i_e *game = generator(len);
	if (game == NULL) {
		fprintf(stderr, "RAN OUT OF MEMORY ALLOCATING GAME\n");
		return 3;
	}

	int pos = search(game, len, steps, &steplen);
	if (len > 1000) goto HERE_I_AM_SKIP_PRINTING;

	for (int i = 0; i < steplen; i++) {
		printf("\033c");
		printer(game, len, steps, i);
		sleep(1);
	}

	printf("\n\n\n\n");
	for (int i = 0; i < steplen; i++) {
		printer(game, len, steps, i);
		printf("\n");
	}

HERE_I_AM_SKIP_PRINTING:
	printf("STUCK IN THE MIDDLE WITH YOU AT %d IN %d STEPS\n", pos, steplen);
	return 0;
}
