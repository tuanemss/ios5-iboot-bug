/*
 * rdsk.h - host-side builder for the 128 KiB HFS+ exploit ramdisk.
 */

#ifndef RDSK_H
#define RDSK_H

#include <stddef.h>
#include <stdint.h>

/* Fixed image geometry. */
#define kRDSKImageSize		0x20000u
#define kRDSKStage1Offset	0x00200u
#define kRDSKStage1MaxSize	0x000F8u
#define kRDSKStage2Offset	0x04000u
#define kRDSKStage2MaxSize	0x04000u
#define kRDSKExtentsOffset	0x1FE00u
#define kRDSKMaxHeadOffsets	8u
#define kRDSKDefaultStage2Base	0x84000000u

/* Target-specific values loaded from target/env. */
struct rdsk_env {
	uint32_t	stage1_base;
	uint32_t	stage2_base;
	uint32_t	extents_buf;
	uint32_t	fake_base;
	uint32_t	chunk_header;
	uint32_t	metadata;
	uint32_t	head_offsets[kRDSKMaxHeadOffsets];
	size_t		head_count;
	uint32_t	size_field;
	uint32_t	bk;
	uint32_t	stage1_max_size;
};

/**
 * Load target/env.
 *
 * \param[in]	path	Path to the env file.
 * \param[out]	env	Parsed target configuration.
 *
 * \return	0 on success, -1 on failure.
 */
int rdsk_env_load(const char *path, struct rdsk_env *env);

/**
 * Build an exploit ramdisk image.
 *
 * \param[in]	env		Target configuration.
 * \param[in]	base_path	Path to the template base.dmg.
 * \param[in]	stage1_path	Path to stage1.bin.
 * \param[in]	stage2_path	Path to stage2.bin.
 * \param[in]	out_path	Path of the image to write.
 *
 * \return	0 on success, -1 on failure.
 */
int rdsk_build(const struct rdsk_env *env, const char *base_path,
	       const char *stage1_path, const char *stage2_path,
	       const char *out_path);

#endif /* RDSK_H */
