// Load a built page in headless Chromium (WebGPU on SwiftShader), print the
// console, and screenshot it. Usage: node run_web.js <dir> <page.html> <out.png> [seconds]
// DISC_ISO=<path> gives the page the disc image when it asks for one;
// PROFILE=<dir> keeps the browser profile (and the saved disc) between runs.
const { chromium } = require('playwright');
const http = require('http');
const fs = require('fs');
const path = require('path');

const [dir, page, out, secs = '10'] = process.argv.slice(2);
const types = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm', '.data': 'application/octet-stream' };
const server = http.createServer((req, res) => {
  const p = path.join(dir, decodeURIComponent(req.url.split('?')[0]));
  fs.stat(p, (err, st) => {
    if (err || !st.isFile()) { res.writeHead(404); res.end(); return; }
    const headers = { 'Content-Type': types[path.extname(p)] || 'application/octet-stream', 'Accept-Ranges': 'bytes',
                      'Cross-Origin-Opener-Policy': 'same-origin', 'Cross-Origin-Embedder-Policy': 'require-corp' };
    const m = /bytes=(\d+)-(\d*)/.exec(req.headers.range || '');
    let start = 0, end = st.size - 1, status = 200;
    if (m) { start = +m[1]; end = m[2] ? Math.min(+m[2], end) : end; status = 206; headers['Content-Range'] = `bytes ${start}-${end}/${st.size}`; }
    headers['Content-Length'] = end - start + 1;
    res.writeHead(status, headers);
    if (req.method === 'HEAD') { res.end(); return; }
    fs.createReadStream(p, { start, end }).pipe(res);
  });
}).listen(process.env.PROFILE ? 8765 : 0, async () => {  // the saved disc belongs to the origin, so a kept profile needs a fixed port
  const port = server.address().port;
  const launch = { args: ['--js-flags=--no-wasm-trap-handler', '--enable-unsafe-webgpu', '--enable-features=Vulkan',
    '--use-vulkan=swiftshader', '--autoplay-policy=no-user-gesture-required', '--use-webgpu-adapter=swiftshader', '--use-angle=swiftshader'] };
  // VIEWPORT=WxH sets the window size (default 1400x1200).
  const [vw, vh] = (process.env.VIEWPORT || '1400x1200').split('x').map(Number);
  const viewport = { width: vw, height: vh };
  const browser = process.env.PROFILE ? await chromium.launchPersistentContext(process.env.PROFILE, { ...launch, viewport })
                                      : await chromium.launch(launch);
  const tab = process.env.PROFILE ? browser.pages()[0] || await browser.newPage() : await browser.newPage({ viewport });
  tab.on('console', m => console.log(`[${m.type()}] ${m.text()}`));
  tab.on("pageerror", e => console.log(`[pageerror] ${e.stack || e.message}`));
  if (process.env.AUDIO_WAV) await tab.addInitScript(() => { globalThis.keroAudioCapture = []; });
  await tab.goto(`http://localhost:${port}/${page}`);
  if (process.env.DISC_ISO) {
    const input = await tab.waitForSelector('#kero-disc-file', { timeout: 5000 }).catch(() => null);
    if (input) {
      const t0 = Date.now();
      await input.setInputFiles(process.env.DISC_ISO);
      await tab.waitForFunction(() => !document.querySelector('#kero-disc') || /match|not|no |cut|could|damaged|support|Convert/.test(document.querySelector('#kero-disc-status').textContent), null, { timeout: 600000 });
      const refused = await tab.evaluate(() => document.querySelector('#kero-disc-status')?.textContent);
      console.log(refused ? `[run_web] disc refused: ${refused}` : `[run_web] disc imported in ${((Date.now() - t0) / 1000).toFixed(1)}s`);
    }
  }
  if (process.env.SAVE_JSON) {
    // SAVE_JSON=<file>: a JSON map of /save paths to base64 contents (as the
    // console snippet in port/README.md exports them). Written into the page's save
    // folder, then the page reloads so the game reads them.
    const files = JSON.parse(fs.readFileSync(process.env.SAVE_JSON, 'utf8'));
    await tab.waitForFunction(() => typeof FS !== 'undefined' && FS.analyzePath('/save').exists, null, { timeout: 600000 });
    await tab.evaluate((files) => new Promise((resolve, reject) => {
      for (const [path, data] of Object.entries(files)) {
        FS.mkdirTree(path.slice(0, path.lastIndexOf('/')));
        FS.writeFile(path, Uint8Array.from(atob(data), (c) => c.charCodeAt(0)));
      }
      FS.syncfs(false, (error) => error ? reject(error) : resolve());
    }), files);
    console.log(`[run_web] wrote ${Object.keys(files).length} save files`);
    await tab.reload();
  }
  if (process.env.PAGE_BG) await tab.evaluate((bg) => { document.body.style.background = bg; document.querySelectorAll('canvas').forEach((c) => c.style.background = bg); }, process.env.PAGE_BG);
  if (process.env.RESIZE_AT) { await tab.waitForTimeout(parseFloat(process.env.RESIZE_AT) * 1000); await tab.setViewportSize({ width: 1900, height: 1100 }); await tab.evaluate(() => { const c = document.querySelector('canvas'); c.style.width = '1800px'; c.style.height = '1000px'; }); }
  if (process.env.HOLD_KEYS) {
    // HOLD_KEYS=ArrowDown+ArrowLeft@60 holds those keys down from 60 seconds in.
    const [keys, at] = process.env.HOLD_KEYS.split('@');
    setTimeout(async () => { for (const key of keys.split('+')) await tab.keyboard.down(key); }, parseFloat(at || '0') * 1000);
  }
  if (process.env.PRESS_KEY) { for (let i = 0; i < 20; i++) { await tab.waitForTimeout(1000); await tab.keyboard.down(process.env.PRESS_KEY); await tab.waitForTimeout(150); await tab.keyboard.up(process.env.PRESS_KEY); } }
  if (process.env.SHOT_EVERY) {
    // Also a screenshot every SHOT_EVERY seconds, as out-1.png, out-2.png...
    const every = parseFloat(process.env.SHOT_EVERY);
    for (let i = 1; i * every < parseFloat(secs); i++) {
      await tab.waitForTimeout(every * 1000);
      await (await tab.$('canvas')).screenshot({ path: out.replace('.png', `-${i}.png`) });
    }
    await tab.waitForTimeout((parseFloat(secs) % every) * 1000);
  } else {
    await tab.waitForTimeout(parseFloat(secs) * 1000);
  }
  await (await tab.$('canvas')).screenshot({ path: out });
  if (process.env.AUDIO_WAV) {
    // One WAV per stream (0 = DMA, 1 = disc stream), stereo 16-bit.
    const chunks = await tab.evaluate(() => globalThis.keroAudioCapture.map(([s, r, d]) => [s, r, Array.from(d)]));
    for (const stream of [0, 1]) {
      const mine = chunks.filter((c) => c[0] === stream);
      if (!mine.length) continue;
      const rate = mine[0][1];
      const samples = mine.flatMap((c) => c[2]);
      const buf = Buffer.alloc(44 + samples.length * 2);
      buf.write('RIFF', 0); buf.writeUInt32LE(36 + samples.length * 2, 4); buf.write('WAVEfmt ', 8);
      buf.writeUInt32LE(16, 16); buf.writeUInt16LE(1, 20); buf.writeUInt16LE(2, 22); buf.writeUInt32LE(rate, 24);
      buf.writeUInt32LE(rate * 4, 28); buf.writeUInt16LE(4, 32); buf.writeUInt16LE(16, 34); buf.write('data', 36);
      buf.writeUInt32LE(samples.length * 2, 40);
      // Captured frames are (right, left); WAV wants (left, right).
      for (let i = 0; i < samples.length; i += 2) { buf.writeInt16LE(samples[i + 1], 44 + i * 2); buf.writeInt16LE(samples[i], 46 + i * 2); }
      fs.writeFileSync(process.env.AUDIO_WAV.replace('.wav', `-${stream}.wav`), buf);
      console.log(`[audio] stream ${stream}: ${samples.length / 2} frames at ${rate}Hz`);
    }
  }
  await browser.close();
  server.close();
});
