/*
 * sys_compat.c - AmigaOS 3 / AROS integration helpers
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "sys_compat.h"

#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/utility.h>

#include <string.h>

/*
 * This module deliberately holds no static state: the handler is built
 * to be linked into a Kickstart ROM, where a BSS hunk cannot be placed
 * and static data cannot be written. Everything mutable lives in the
 * caller's handler_global (allocated per handler process) or, for the
 * interrupt callback below, in the interrupt's own data block.
 */

static LONG odfs_amiga_interrupt_entry(APTR data asm("a1"))
{
    odfs_amiga_interrupt_hdr_t *hdr = data;

    return (hdr && hdr->code) ? hdr->code(data) : 0;
}

void odfs_amiga_init_sysbase(void)
{
    /* Nothing to cache: EXEC_BASE_NAME reads AbsExecBase directly. */
}

struct ExecBase *odfs_amiga_sysbase(void)
{
    return *((struct ExecBase **)4L);
}

int odfs_amiga_open_libraries(struct DosLibrary **dosbase_out,
                              struct Library **utilbase_out)
{
    struct DosLibrary *dosbase;
    struct Library *utilbase;

    /*
     * V37 (Kickstart 2.04) is the real floor: the ExAll path calls
     * MatchPatternNoCase() and startup.S may call StackSwap(), both
     * V37. Requiring V37 here turns a latent crash on the short-lived
     * 2.00 ROMs into a clean load failure.
     */
    dosbase = (struct DosLibrary *)
        OpenLibrary((CONST_STRPTR)"dos.library", 37);
    if (!dosbase)
        return 0;

    utilbase = OpenLibrary((CONST_STRPTR)"utility.library", 36);

    *dosbase_out = dosbase;
    *utilbase_out = utilbase;
    return 1;
}

void odfs_amiga_close_libraries(struct DosLibrary *dosbase,
                                struct Library *utilbase)
{
    if (utilbase)
        CloseLibrary(utilbase);
    if (dosbase)
        CloseLibrary((struct Library *)dosbase);
}

void *odfs_amiga_alloc_mem(ULONG size, ULONG flags)
{
    return AllocMem(size, flags);
}

void odfs_amiga_free_mem(void *ptr, ULONG size)
{
    if (ptr)
        FreeMem(ptr, size);
}

struct MsgPort *odfs_amiga_create_msg_port(void)
{
    return CreateMsgPort();
}

void odfs_amiga_delete_msg_port(struct MsgPort *port)
{
    if (port)
        DeleteMsgPort(port);
}

struct IORequest *odfs_amiga_create_io_request(struct MsgPort *port,
                                               ULONG size)
{
    return CreateIORequest(port, size);
}

void odfs_amiga_delete_io_request(struct IORequest *req)
{
    if (req)
        DeleteIORequest(req);
}

LONG odfs_amiga_alloc_signal(LONG num)
{
    return AllocSignal((BYTE)num);
}

void odfs_amiga_free_signal(LONG num)
{
    if (num != -1)
        FreeSignal((BYTE)num);
}

void *odfs_amiga_create_dos_entry(const char *name, LONG type)
{
    struct DosList *dl;
    UBYTE *namebuf;
    size_t namelen;

    if (!name)
        return NULL;

    namelen = strlen(name);
    if (namelen > 30)
        namelen = 30;

    /*
     * Build the DosList entry directly instead of routing the name
     * through MakeDosEntry(), which may normalize names containing
     * AmigaDOS metacharacters such as parentheses.
     */
    dl = AllocMem(sizeof(*dl) + 32u, MEMF_PUBLIC | MEMF_CLEAR);
    if (!dl)
        return NULL;

    namebuf = (UBYTE *)(dl + 1);
    namebuf[0] = (UBYTE)namelen;
    memcpy(namebuf + 1, name, namelen);

    dl->dol_Type = type;
    dl->dol_Name = MKBADDR(namebuf);
    return dl;
}

void odfs_amiga_delete_dos_entry(void *node)
{
    if (node)
        FreeMem(node, sizeof(struct DosList) + 32u);
}

void odfs_amiga_init_interrupt(struct Interrupt *intr,
                               const char *name,
                               APTR data,
                               odfs_amiga_interrupt_fn code)
{
    ((odfs_amiga_interrupt_hdr_t *)data)->code = code;
    intr->is_Node.ln_Type = NT_INTERRUPT;
    intr->is_Node.ln_Pri = 0;
    intr->is_Node.ln_Name = (char *)name;
    intr->is_Data = data;
    intr->is_Code = (void (*)(void))(APTR)odfs_amiga_interrupt_entry;
}

#undef UTILITY_BASE_NAME
#define UTILITY_BASE_NAME utilbase

ULONG odfs_amiga_call_hook_pkt(struct Library *utilbase, struct Hook *hook,
                               APTR object, APTR message)
{
    if (!utilbase)
        return 1;

    return CallHookPkt(hook, object, message);
}
