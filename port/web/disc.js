/* The player's Ribbit King disc. The page ships no game data: the first visit
 * asks for a disc image of GKREB2 (an ISO, or a Dolphin RVZ that rvz.js
 * expands), checks every file on it against KERO_DISC_MANIFEST and keeps it
 * in the origin's private file system (OPFS), so later visits start straight
 * away. port_dvd.c reads files out of the image through Module.keroDisc. */

const KERO_DISC_IMAGE = 'GKREB2.iso';
const KERO_DISC_CHECKED = 'GKREB2.checked'; /* written once the image is saved in full */

/* The disc image's files, from the FST its header points at:
 * { path: { offset, length } }. Throws if `file` is not a GameCube disc. */
async function keroReadFst(file) {
    const header = new DataView(await file.slice(0, 0x440).arrayBuffer());
    if (file.size < 0x440 || header.getUint32(0x1C) !== 0xC2339F3D) {
        throw new Error('This is not a GameCube disc image.');
    }
    const fstOffset = header.getUint32(0x424);
    const fstSize = header.getUint32(0x428);
    if (fstOffset + fstSize > file.size) {
        throw new Error('This disc image is cut short.');
    }
    const fst = new DataView(await file.slice(fstOffset, fstOffset + fstSize).arrayBuffer());
    const count = fst.getUint32(8);
    const names = count * 12;
    const decoder = new TextDecoder('latin1');
    const nameAt = (offset) => {
        let end = names + offset;
        while (end < fst.byteLength && fst.getUint8(end) !== 0) {
            end++;
        }
        return decoder.decode(new Uint8Array(fst.buffer, names + offset, end - names - offset));
    };
    const files = {};
    const dirs = [{ path: '', end: count }];
    for (let i = 1; i < count; i++) {
        while (i >= dirs[dirs.length - 1].end) {
            dirs.pop();
        }
        const word = fst.getUint32(i * 12);
        const path = dirs[dirs.length - 1].path + nameAt(word & 0xFFFFFF);
        if (word >>> 24) {
            dirs.push({ path: path + '/', end: fst.getUint32(i * 12 + 8) });
        } else {
            files[path] = { offset: fst.getUint32(i * 12 + 4), length: fst.getUint32(i * 12 + 8) };
        }
    }
    return files;
}

/* The game ID at the start of the image, e.g. GKREB2. */
async function keroGameId(file) {
    return new TextDecoder('latin1').decode(await file.slice(0, 6).arrayBuffer());
}

/* CRC-32 (the zlib one), a chunk at a time. */
const keroCrcTable = (() => {
    const table = new Uint32Array(256);
    for (let n = 0; n < 256; n++) {
        let c = n;
        for (let k = 0; k < 8; k++) {
            c = c & 1 ? 0xEDB88320 ^ (c >>> 1) : c >>> 1;
        }
        table[n] = c >>> 0;
    }
    return table;
})();

function keroCrc32(crc, bytes) {
    crc = ~crc;
    for (let i = 0; i < bytes.length; i++) {
        crc = keroCrcTable[(crc ^ bytes[i]) & 0xFF] ^ (crc >>> 8);
    }
    return ~crc >>> 0;
}

/* Checks `file` against the manifest, calling progress(fraction) as it reads.
 * Throws with the reason if the image is not the disc the port was made for. */
async function keroVerifyDisc(file, progress) {
    const id = await keroGameId(file);
    if (id !== 'GKREB2') {
        throw new Error(`This is ${id}, not the North American Ribbit King disc (GKREB2).`);
    }
    const files = await keroReadFst(file);
    const wanted = Object.keys(KERO_DISC_MANIFEST);
    let total = 0;
    for (const path of wanted) {
        const entry = files[path];
        if (!entry) {
            throw new Error(`The disc image has no ${path}.`);
        }
        if (entry.length !== KERO_DISC_MANIFEST[path][0] || entry.offset + entry.length > file.size) {
            throw new Error(`${path} on this disc image is not the expected size.`);
        }
        total += entry.length;
    }
    let done = 0;
    for (const path of wanted) {
        const entry = files[path];
        let crc = 0;
        for (let pos = 0; pos < entry.length; pos += 1 << 24) {
            const end = Math.min(entry.length, pos + (1 << 24));
            const bytes = new Uint8Array(await file.slice(entry.offset + pos, entry.offset + end).arrayBuffer());
            crc = keroCrc32(crc, bytes);
            done += bytes.length;
            progress(done / total);
        }
        if (crc !== KERO_DISC_MANIFEST[path][1]) {
            throw new Error(`${path} on this disc image does not match the retail disc.`);
        }
    }
    return files;
}

/* The page's prompt for the disc, shown over the canvas until one is given. */
function keroDiscPrompt() {
    const overlay = document.createElement('div');
    overlay.id = 'kero-disc';
    overlay.style.cssText = 'position:fixed;inset:0;display:flex;align-items:center;justify-content:center;' +
        'background:#111;color:#eee;font:16px/1.5 system-ui,sans-serif;z-index:10;padding:16px';
    overlay.innerHTML =
        '<div style="max-width:32em;text-align:center;border:2px dashed #666;border-radius:12px;padding:32px">' +
        '<h1 style="font-size:24px;margin:0 0 12px">Ribbit King</h1>' +
        '<p style="margin:0 0 16px">Drop your Ribbit King disc image (an .iso or .rvz of the North American ' +
        'GameCube disc, GKREB2) here, or choose it below. It is checked, then kept in this browser, ' +
        'so you only do this once.</p>' +
        '<input type="file" id="kero-disc-file" accept=".iso,.gcm,.rvz">' +
        '<p id="kero-disc-status" style="margin:16px 0 0;min-height:1.5em"></p></div>';
    document.body.appendChild(overlay);
    return overlay;
}

async function keroDiscRoot() {
    return navigator.storage.getDirectory();
}

/* The saved image, or null if this browser has none (or only part of one). */
async function keroSavedDisc() {
    try {
        const root = await keroDiscRoot();
        const image = await (await root.getFileHandle(KERO_DISC_IMAGE)).getFile();
        const checked = await (await root.getFileHandle(KERO_DISC_CHECKED)).getFile();
        return Number(await checked.text()) === image.size ? image : null;
    } catch (e) {
        return null;
    }
}

/* Saves `file` in this browser, a plain disc image or an RVZ one expanded,
 * and checks it in full; returns the saved copy. Nothing is kept unless the
 * check passes. */
async function keroImportDisc(file, status) {
    const show = (what) => (f) => { status.textContent = `${what}… ${Math.floor(f * 100)}%`; };
    const rvz = await keroIsRvz(file) ? await keroOpenRvz(file) : null;
    const id = rvz ? new TextDecoder('latin1').decode(rvz.discHeader.subarray(0, 6)) : await keroGameId(file);
    if (id !== 'GKREB2') {
        throw new Error(`This is ${id}, not the North American Ribbit King disc (GKREB2).`);
    }
    if (!rvz) {
        /* A plain image is checked before it is copied. */
        await keroVerifyDisc(file, show('Checking the disc'));
    }
    const root = await keroDiscRoot();
    await root.removeEntry(KERO_DISC_CHECKED).catch(() => {});
    const handle = await root.getFileHandle(KERO_DISC_IMAGE, { create: true });
    try {
        const writable = await handle.createWritable();
        if (rvz) {
            try {
                await keroExpandRvz(rvz, writable, show('Unpacking the disc'));
            } catch (e) {
                await writable.abort();
                throw e;
            }
            await writable.close();
        } else {
            let written = 0;
            const counter = new TransformStream({
                transform(chunk, controller) {
                    written += chunk.length;
                    show('Saving the disc in this browser')(written / file.size);
                    controller.enqueue(chunk);
                },
            });
            await file.stream().pipeThrough(counter).pipeTo(writable);
        }
        const saved = await handle.getFile();
        if (rvz) {
            await keroVerifyDisc(saved, show('Checking the disc'));
        }
        const checked = await (await root.getFileHandle(KERO_DISC_CHECKED, { create: true })).createWritable();
        await checked.write(String(saved.size));
        await checked.close();
    } catch (e) {
        await root.removeEntry(KERO_DISC_IMAGE).catch(() => {});
        throw e.name === 'Error' ? e : new Error(`The disc could not be saved in this browser (${e.message}).`);
    }
    if (navigator.storage.persist) {
        await navigator.storage.persist();
    }
    return handle.getFile();
}

/* Resolves with the disc image once one is saved and checked. */
async function keroLoadDisc() {
    const saved = await keroSavedDisc();
    if (saved) {
        try {
            /* It was checked in full before it was saved. */
            if (await keroGameId(saved) === 'GKREB2') {
                return { file: saved, files: await keroReadFst(saved) };
            }
        } catch (e) {
        }
    }
    const overlay = keroDiscPrompt();
    const status = overlay.querySelector('#kero-disc-status');
    return new Promise((resolve) => {
        const take = async (file) => {
            if (!file) {
                return;
            }
            try {
                const copy = await keroImportDisc(file, status);
                const files = await keroReadFst(copy);
                overlay.remove();
                resolve({ file: copy, files });
            } catch (e) {
                status.textContent = e.message;
            }
        };
        overlay.querySelector('#kero-disc-file').addEventListener('change', (e) => take(e.target.files[0]));
        overlay.addEventListener('dragover', (e) => e.preventDefault());
        overlay.addEventListener('drop', (e) => {
            e.preventDefault();
            take(e.dataTransfer.files[0]);
        });
    });
}

Module.preRun = Module.preRun || [];
Module.preRun.push(() => {
    addRunDependency('kero-disc');
    keroLoadDisc().then((disc) => {
        Module.keroDisc = disc;
        removeRunDependency('kero-disc');
    });
});
