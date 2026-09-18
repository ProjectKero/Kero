#include <dolphin/types.h>
#include <dolphin/os.h>

/**
 * @note Address: 0x8007A4C4
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to MaybeReceiveBlockingQueueMessage
 * (game/ReceiveBlockingQueueMessage.c) but for the queue at ctx+0x1A50
 * instead of ctx+0x1A70. 2 confirmed real `bl` callers, both still
 * undecompiled:
 *  - fn_8007A068 (0x8007A214, 1 site) - the same 0x2C4-byte dispatcher
 *    that also calls MaybeReceiveBlockingQueueMessage twice.
 *  - fn_80079C28 (0x80079C40, 1 site) - a worker-loop shape traced in
 *    full via disasm: receive from THIS queue (0x1A50) into a message
 *    value, resolve an item/table entry via fn_800D3C90, scan a
 *    counted list for entries whose type byte equals 1 and for each one
 *    call fn_8012782C (game/sweep/sweep_80127D20.c's own
 *    fn_80127D20 nibble-stream-cursor-init function - see that file's
 *    comment) on a computed table address, then unconditionally call
 *    MaybeSendBlockingQueueMessage (ctx+0x1A70, game/
 *    SendBlockingQueueMessage.c) before looping back to receive again.
 *    This is a real, additional data point for sweep_80127D20.c's own
 *    open "audio vs. message-payload" question - a genuine worker
 *    thread processing loop that receives a queued message, then feeds
 *    per-item table data through fn_8012782C's cursor for items flagged
 *    type==1, favoring the message-payload/decoder reading over the
 *    audio one (still not treated as fully confirmed, since fn_80079C28
 *    itself isn't independently landed and the item table's real
 *    contents aren't decoded).
 */
OSMessage MaybeReceiveBlockingQueueMessage2(u8 *ctx) {
    OSMessage msg;

    OSReceiveMessage((OSMessageQueue *) (ctx + 0x1A50), &msg, OS_MESSAGE_BLOCK);
    return msg;
}
