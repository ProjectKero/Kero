// Pause a hung page and print the JS/wasm stack. Usage: node stack_web.js <dir> <page.html> [seconds]
const { chromium } = require('playwright');
const http = require('http'); const fs = require('fs'); const path = require('path');
const [dir, page, secs = '6'] = process.argv.slice(2);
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
}).listen(0, async () => {
  const browser = await chromium.launch({ args: ['--js-flags=--no-wasm-trap-handler', '--enable-unsafe-webgpu', '--enable-features=Vulkan',
    '--use-vulkan=swiftshader', '--use-webgpu-adapter=swiftshader', '--use-angle=swiftshader'] });
  const tab = await browser.newPage();
  tab.on('console', m => console.log(`[${m.type()}] ${m.text()}`));
  const cdp = await tab.context().newCDPSession(tab);
  await cdp.send('Debugger.enable');
  let pauses = 0;
  cdp.on('Debugger.paused', async ev => {
    for (const f of ev.callFrames.slice(0, 25)) console.log('  at', f.functionName, f.url.split('/').pop(), f.location.lineNumber);
    if (process.env.EVAL) {
      const fr = ev.callFrames.find(f => f.functionName === (process.env.EVAL_FRAME || ev.callFrames[0].functionName));
      if (fr) { const r = await cdp.send('Debugger.evaluateOnCallFrame', { callFrameId: fr.callFrameId, expression: process.env.EVAL, returnByValue: true }); console.log('[eval]', JSON.stringify(r.result.value ?? r.result.description ?? r)); }
    }
    if (process.env.LOCALS_FRAME) {
      const fr = ev.callFrames.find(f => f.functionName === process.env.LOCALS_FRAME);
      if (fr) for (const sc of fr.scopeChain.filter(s => s.type === 'local')) {
        const props = await cdp.send('Runtime.getProperties', { objectId: sc.object.objectId, ownProperties: true });
        console.log('[locals]', props.result.map(p => p.name + '=' + (p.value && (p.value.value ?? p.value.description))).join(' '));
      }
    }
    if (++pauses >= (+process.env.PAUSES || 1)) process.exit(0);
    await cdp.send('Debugger.resume');
    setTimeout(() => cdp.send('Debugger.pause'), 1000);
  });
  tab.goto(`http://localhost:${server.address().port}/${page}`).catch(() => {});
  await new Promise(r => setTimeout(r, parseFloat(secs) * 1000));
  await cdp.send('Debugger.pause');
  await new Promise(r => setTimeout(r, 10000));
  console.log('no pause'); process.exit(1);
});
