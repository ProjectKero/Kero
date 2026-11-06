// Load a page and poll wasm heap size and elapsed time until it crashes. Usage: node mem_web.js <dir> <page.html> [seconds]
const { chromium } = require('playwright');
const http = require('http'); const fs = require('fs'); const path = require('path');
const [dir, page, secs = '20'] = process.argv.slice(2);
const types = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm' };
const server = http.createServer((req, res) => {
  const p = path.join(dir, decodeURIComponent(req.url.split('?')[0]));
  fs.readFile(p, (err, data) => { if (err) { res.writeHead(404); res.end(); return; }
    res.writeHead(200, { 'Content-Type': types[path.extname(p)] || 'application/octet-stream' }); res.end(data); });
}).listen(0, async () => {
  const browser = await chromium.launch({ dumpio: !!process.env.DUMPIO, args: [...(process.env.DUMPIO ? ['--enable-logging=stderr', '--v=0'] : []), '--enable-unsafe-webgpu', '--enable-features=Vulkan',
    '--use-vulkan=swiftshader', '--use-webgpu-adapter=swiftshader', '--use-angle=swiftshader'] });
  const tab = await browser.newPage();
  const t0 = Date.now();
  tab.on('console', m => console.log(`${Date.now() - t0}ms [${m.type()}] ${m.text()}`));
  tab.on('pageerror', e => console.log(`[pageerror] ${e.stack || e.message}`));
  tab.on('crash', () => { console.log(`${Date.now() - t0}ms CRASH`); process.exit(2); });
  tab.goto(`http://localhost:${server.address().port}/${page}`).catch(() => {});
  for (let i = 0; i < parseFloat(secs) * 4; i++) {
    await new Promise(r => setTimeout(r, 250));
    const m = await Promise.race([tab.evaluate(() => (typeof HEAP8 !== 'undefined' ? HEAP8.length : -1)).catch(e => 'err'),
                                  new Promise(r => setTimeout(() => r('busy'), 200))]);
    console.log(`${Date.now() - t0}ms heap=${m}`);
  }
  process.exit(0);
});
