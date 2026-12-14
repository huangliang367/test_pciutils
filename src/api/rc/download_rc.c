#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/shm.h>
#include <unistd.h>
#include <sys/mman.h>
#include <linux/fb.h>
#include <errno.h>
#include <sys/stat.h>
#include <time.h>
#include <sys/time.h>
#include <pthread.h>

#include "download_rc.h"

int main(int argc, char *argv[])
{
	struct rc_context_t *ctx = NULL;

	if (argc != 2) {
		fprintf(stderr, "Usage: %s <file_path>\n", argv[0]);
		return EXIT_FAILURE;
	}

	ctx = calloc(1, sizeof(*ctx));
	if (NULL == ctx) {
		fprintf(stderr, "Failed to allocate memory for context\n");
		return EXIT_FAILURE;
	}

	snprintf(ctx->file_path, sizeof(ctx->file_path), "%s", argv[1]);

	printf("Downloading RC file: %s\n", ctx->file_path);

	free(ctx);

	return EXIT_SUCCESS;
}