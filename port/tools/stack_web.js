// Pause a hung page and print the JS/wasm stack. Usage: node stack_web.js <dir> <page.html> [seconds]
const { chromium } = require('playwright');
const http = require('http'); const fs = require('fs'); const path = require('path');
const [dir, page, secs = '6'] = process.argv.slice(2);
const types = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm' };
const server = http.createServer((req, res) => {
  const p = path.join(dir, decodeURIComponent(req.url.split('?')[0]));
  fs.readFile(p, (err, data) => { if (err) { res.writeHead(404); res.end(); return; }
    res.writeHead(200, { 'Content-Type': types[path.extname(p)] || 'application/octet-stream' }); res.end(data); });
}).listen(0, async () => {
  const browser = await chromium.launch({ args: ['--js-flags=--no-wasm-trap-handler', '--enable-unsafe-webgpu', '--enable-features=Vulkan',
    '--use-vulkan=swiftshader', '--use-webgpu-adapter=swiftshader', '--use-angle=swiftshader'] });
  const tab = await browser.newPage();
  tab.on('console', m => console.log(`[${m.type()}] ${m.text()}`));
  const cdp = await tab.context().newCDPSession(tab);
  await cdp.send('Debugger.enable');
  cdp.on('Debugger.paused', ev => {
    for (const f of ev.callFrames.slice(0, 25)) console.log('  at', f.functionName, f.url.split('/').pop(), f.location.lineNumber);
    process.exit(0);
  });
  tab.goto(`http://localhost:${server.address().port}/${page}`).catch(() => {});
  await new Promise(r => setTimeout(r, parseFloat(secs) * 1000));
  await cdp.send('Debugger.pause');
  await new Promise(r => setTimeout(r, 10000));
  console.log('no pause'); process.exit(1);
});
