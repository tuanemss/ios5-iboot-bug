/*
 * main.c - CLI front end for the exploit ramdisk builder.
 */

#include "rdsk.h"

#include <stdio.h>
#include <stdlib.h>

#define kPathMaxSize	1024u

static int make_path(char *path, size_t capacity, const char *directory,
		     const char *name);
static void usage(const char *program);

static int
make_path(char *path, size_t capacity, const char *directory, const char *name)
{
	int length;

	length = snprintf(path, capacity, "%s/%s", directory, name);
	return (length < 0 || (size_t)length >= capacity) ? -1 : 0;
}

static void
usage(const char *program)
{
	fprintf(stderr,
		"usage: %s <target_dir> <stage1.bin> <stage2.bin> <out.dmg>\n",
		program);
}

int
main(int argc, char **argv)
{
	char env_path[kPathMaxSize];
	char base_path[kPathMaxSize];
	const char *target_dir;
	struct rdsk_env env;

	if (argc != 5) {
		usage(argv[0]);
		return EXIT_FAILURE;
	}
	target_dir = argv[1];
	if (make_path(env_path, sizeof(env_path), target_dir, "env") < 0 ||
	    make_path(base_path, sizeof(base_path), target_dir, "base.dmg") < 0) {
		fprintf(stderr, "rdsk: target directory path is too long: %s\n",
			target_dir);
		return EXIT_FAILURE;
	}
	if (rdsk_env_load(env_path, &env) < 0)
		return EXIT_FAILURE;
	if (rdsk_build(&env, base_path, argv[2], argv[3], argv[4]) < 0)
		return EXIT_FAILURE;

	printf("output:     %s (%u bytes)\n"
	       "stage1:     VA 0x%08x, image offset 0x%x\n"
	       "stage2:     VA 0x%08x, image offset 0x%x\n"
	       "fake chunk: VA 0x%08x (fd 0x%08x, bk 0x%08x, "
	       "free-list heads: %zu)\n",
	       argv[4], kRDSKImageSize,
	       env.stage1_base, kRDSKStage1Offset,
	       env.stage2_base, kRDSKStage2Offset,
	       env.fake_base, env.stage1_base, env.bk, env.head_count);
	return EXIT_SUCCESS;
}
