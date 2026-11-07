// Load a page, wait, then evaluate an expression in it every few seconds.
// Usage: node probe_web.js <dir> <page.html> <seconds> <js expression>
const { chromium } = require('playwright');
const http = require('http'); const fs = require('fs'); const path = require('path');
const [dir, page, secs, expr] = process.argv.slice(2);
const types = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm' };
const server = http.createServer((req, res) => {
  const p = path.join(dir, decodeURIComponent(req.url.split('?')[0]));
  fs.readFile(p, (err, data) => { if (err) { res.writeHead(404); res.end(); return; }
    res.writeHead(200, { 'Content-Type': types[path.extname(p)] || 'application/octet-stream' }); res.end(data); });
}).listen(0, async () => {
  const browser = await chromium.launch({ args: ['--js-flags=--no-wasm-trap-handler', '--enable-unsafe-webgpu', '--enable-features=Vulkan',
    '--use-vulkan=swiftshader', '--use-webgpu-adapter=swiftshader', '--use-angle=swiftshader'] });
  const tab = await browser.newPage();
  tab.on('console', m => { if (!/aurora::card/.test(m.text())) console.log(`[${m.type()}] ${m.text()}`); });
  tab.on('pageerror', e => console.log(`[pageerror] ${e.stack || e.message}`));
  tab.on('crash', () => { console.log('[crash] renderer crashed'); process.exit(2); });
  await tab.goto(`http://localhost:${server.address().port}/${page}`);
  const end = Date.now() + parseFloat(secs) * 1000;
  while (Date.now() < end) {
    await new Promise(r => setTimeout(r, 10000));
    const v = await Promise.race([tab.evaluate(expr).catch(e => 'error ' + e.message), new Promise(r => setTimeout(() => r('evaluate timed out'), 5000))]);
    console.log('[probe]', JSON.stringify(v));
  }
  process.exit(0);
});
