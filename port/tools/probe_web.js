// Load a page, wait, then evaluate an expression in it every few seconds.
// Usage: node probe_web.js <dir> <page.html> <seconds> <js expression>
const { chromium } = require('playwright');
const http = require('http'); const fs = require('fs'); const path = require('path');
const [dir, page, secs, expr] = process.argv.slice(2);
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
  const tab = await browser.newPage(process.env.VIEW ? { viewport: { width: 1400, height: 1200 } } : {});
  tab.on('console', m => { if (!/aurora::card/.test(m.text())) console.log(`[${m.type()}] ${m.text()}`); });
  tab.on('pageerror', e => console.log(`[pageerror] ${e.stack || e.message}`));
  tab.on('crash', () => { console.log('[crash] renderer crashed'); process.exit(2); });
  if (process.env.INIT) await tab.addInitScript(process.env.INIT);
  await tab.goto(`http://localhost:${server.address().port}/${page}`);
  const end = Date.now() + parseFloat(secs) * 1000;
  while (Date.now() < end) {
    await new Promise(r => setTimeout(r, 10000));
    const v = await Promise.race([tab.evaluate(expr).catch(e => 'error ' + e.message), new Promise(r => setTimeout(() => r('evaluate timed out'), 5000))]);
    console.log('[probe]', JSON.stringify(v));
  }
  if (process.env.SHOT) { const r = await Promise.race([tab.screenshot({ path: process.env.SHOT, timeout: 20000 }).then(() => 'shot ok').catch(e => 'shot failed ' + e.message), new Promise(r => setTimeout(() => r('shot timed out'), 25000))]); console.log('[probe]', r); }
  process.exit(0);
});
