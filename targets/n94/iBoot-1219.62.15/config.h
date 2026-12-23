/* N94AP (iPhone 4,1), iOS 5.1.1 9B206, iBoot-1219.62.15 */

#ifndef CONFIG_H
#define CONFIG_H

#define CACHELINE_SIZE                 (0x20) 

#define STAGE1_STACK                   (0x9FF4B8AC)
#define STAGE1_HFS_CONTEXT             (0x9FF3C5E0)
#define STAGE1_HFS_WRAPPER             (0x9FF14E89)

#define PRINTF                         (0x9FF2CA8C + 1)
#define MEMSET                         (0x9FF2D0FC)
#define ARM_CLEAN_CACHES               (0x9FF1C3AC)
#define DISABLE_INTERRUPTS             (0x9FF00778)
#define PLATFORM_INIT                  (0x9FF1994C + 1)
#define FIND_BOOT_IMAGES               (0x9FF00B58 + 1)
#define IMAGE_LOAD_TYPE                (0x9FF1EF30 + 1)
#define PREPARE_AND_JUMP               (0x9FF1A8F8 + 1)

#define HEAP_METADATA                  (0x9FF3CB00)
#define HEAP_BLOCKSIZE_SHIFT           0x5
#define HEAP_CHUNKS                    {0x9FF47EE0, 0x8C000000}

#define IMAGE3_PATCH                   (0x9FF16254)
#define IMAGE_LIST_PRINT               (0x9FF15E54)

#define IMAGE3_TYPE_IBOB               (0x69626F62)
#define IBOB_LOAD_ADDR                 (0x80000000)
#define IBOB_MAX_SIZE                  (0x00100000)
#define BOOT_IBOOT                     (2)

#endif
