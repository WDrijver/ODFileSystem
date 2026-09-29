/*
 * amiga_target_compat.h - AmigaOS 3 / AROS source compatibility
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef ODFS_AMIGA_TARGET_COMPAT_H
#define ODFS_AMIGA_TARGET_COMPAT_H

#define ODFS_AMIGA_OS4 0

/*
 * The m68k handler must be able to run straight out of ROM, where there
 * is no writable static storage, so it cannot keep SysBase in a global.
 * Point the NDK's inline library-call macros at AbsExecBase (address 4)
 * instead: it is the OS's own copy and is valid from the first
 * instruction. As a bonus this assembles to absolute-short addressing,
 * two bytes shorter than a global fetch and with no relocation.
 *
 * This must be defined before any inline library header is pulled in,
 * which is why every Amiga translation unit includes this header ahead
 * of its proto headers.
 */
struct ExecBase;
#define EXEC_BASE_NAME (*(struct ExecBase **)4L)

/*
 * OS4 V51+ shutdown packet. OS3 DOS never sends it, but accepting it
 * unconditionally keeps the shared packet loop free of OS conditionals.
 */
#ifndef ACTION_SHUTDOWN
#define ACTION_SHUTDOWN 3000
#endif

#endif /* ODFS_AMIGA_TARGET_COMPAT_H */
