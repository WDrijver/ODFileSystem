/*
 * sys_compat.h - Amiga-family OS integration boundary
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef ODFS_AMIGA_SYS_COMPAT_H
#define ODFS_AMIGA_SYS_COMPAT_H

/* First: it redirects the inline library-call macros below. */
#include "amiga_target_compat.h"

#include <exec/types.h>
#include <exec/execbase.h>
#include <exec/io.h>
#include <exec/interrupts.h>
#include <exec/libraries.h>
#include <exec/memory.h>
#include <exec/ports.h>
#include <dos/dos.h>
#include <dos/dosextens.h>
#include <dos/filehandler.h>

#include <stddef.h>

struct Hook;

typedef LONG (*odfs_amiga_interrupt_fn)(APTR data);

/*
 * Header every interrupt payload must start with. The trampoline in
 * sys_compat.c reads the callback back out of is_Data instead of
 * holding it in a static, which the ROM build cannot have.
 */
typedef struct odfs_amiga_interrupt_hdr {
    odfs_amiga_interrupt_fn code;
} odfs_amiga_interrupt_hdr_t;

#if ODFS_AMIGA_OS4
extern struct ExecBase *SysBase;
extern struct DosLibrary *DOSBase;
#endif

void odfs_amiga_init_sysbase(void);
struct ExecBase *odfs_amiga_sysbase(void);

/*
 * Library bases are handed back to the caller and kept in its
 * handler_global rather than in statics of this module. A ROM-resident
 * handler has no writable static storage at all, and even from disk the
 * old shared-globals arrangement made every instance share one set of
 * bases (so the first instance to shut down closed them under the
 * others' feet). Each instance now opens and closes its own.
 */
int odfs_amiga_open_libraries(struct DosLibrary **dosbase_out,
                              struct Library **utilbase_out);
void odfs_amiga_close_libraries(struct DosLibrary *dosbase,
                                struct Library *utilbase);

void *odfs_amiga_alloc_mem(ULONG size, ULONG flags);
void odfs_amiga_free_mem(void *ptr, ULONG size);

struct MsgPort *odfs_amiga_create_msg_port(void);
void odfs_amiga_delete_msg_port(struct MsgPort *port);
struct IORequest *odfs_amiga_create_io_request(struct MsgPort *port,
                                               ULONG size);
void odfs_amiga_delete_io_request(struct IORequest *req);

LONG odfs_amiga_alloc_signal(LONG num);
void odfs_amiga_free_signal(LONG num);

/*
 * Allocate a DosList entry (device or volume node) with the given
 * dol_Type and a BCPL copy of name, all other fields zeroed. The
 * returned node must be released with odfs_amiga_delete_dos_entry()
 * after it has been removed from the DOS list.
 */
void *odfs_amiga_create_dos_entry(const char *name, LONG type);
void odfs_amiga_delete_dos_entry(void *node);

/* data must point at a struct whose first member is an
 * odfs_amiga_interrupt_hdr_t; the callback is stored there. */
void odfs_amiga_init_interrupt(struct Interrupt *intr,
                               const char *name,
                               APTR data,
                               odfs_amiga_interrupt_fn code);

ULONG odfs_amiga_call_hook_pkt(struct Library *utilbase, struct Hook *hook,
                               APTR object, APTR message);

#endif /* ODFS_AMIGA_SYS_COMPAT_H */
