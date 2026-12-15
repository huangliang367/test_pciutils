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

#include "rk_pcie_rc.h"
#include "download_rc.h"
#include "cc_cmp_rc_pcie.h"

int main(int argc, char *argv[])
{
	struct rc_context_t *ctx = NULL;
	int ret = 0;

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
	
	ret = rk_pcie_get_pci_bus_address(VENDOR_ID, DEVICE_ID, &ctx->dev_bus);
	if (0 == ret) {
		for (int i = 0; i < ctx->dev_bus.dev_max_num; i++) {
			fprintf(stdout, "pci_bus_address: %s\n", ctx->dev_bus.pci_bus_address[i]);
		}
	} else {
		fprintf(stderr, "Failed to get pci bus address\n");
	}

	free(ctx);

	return EXIT_SUCCESS;
}