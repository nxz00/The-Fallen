// Run from the project root with Playwright available on NODE_PATH.
const assert = require('node:assert/strict');
const { spawn } = require('node:child_process');
const { readFile } = require('node:fs/promises');
const { createInterface } = require('node:readline');
const { chromium } = require('playwright');

async function run() {
  const browser = await chromium.launch({ headless: true });
  const game = spawn('./Das Spiel selbst/TheFallen', process.env.FALLEN_PLUS ? ['--bridge','--plus'] : ['--bridge'], {
    stdio: ['pipe', 'pipe', 'inherit']
  });
  const lines = createInterface({ input: game.stdout })[Symbol.asyncIterator]();
  const stopped = new Promise(resolve => {
    game.on('error', resolve);
    game.stdin.on('error', resolve);
    game.on('exit', (code, signal) => resolve(new Error('Bridge exited: ' + (signal || code))));
  });
  async function response() {
    for (;;) {
      const { value, done } = await lines.next();
      if (done) throw new Error('Bridge closed before returning STATE');
      if (value.startsWith('STATE ')) return JSON.parse(value.slice(6));
    }
  }
  try {
    const page = await browser.newPage({ viewport: { width: 1280, height: 720 } });
    await page.exposeFunction('advance', async input => {
      game.stdin.write(input + '\n');
      let timer;
      try {
        const state = await Promise.race([
          response(), stopped.then(error => { throw error; }),
          new Promise((_, reject) => {
            timer = setTimeout(() => reject(new Error('No STATE for ' + input)), 180000);
          })
        ]);
        console.log(input, state);
        const bitmap = await readFile('.build/browser.bmp', 'base64');
        return { state, bitmap };
      } finally {
        clearTimeout(timer);
      }
    });
    await page.setContent(`<style>body{margin:0;background:black}img{display:block;width:100vw;height:100vh;object-fit:contain}</style>
      <img alt="The Fallen">
      <script>
        const keys = new Set(), screenImage = document.querySelector('img');
        const nameOf = e => ({ Enter:'return', ShiftLeft:'lshift', Space:'space' })[e.code] || e.key.toLowerCase();
        let buttons = 0, dx = 0, dy = 0;
        onkeydown = e => { e.preventDefault(); keys.add(nameOf(e)); };
        onkeyup = e => keys.delete(nameOf(e));
        oncontextmenu = e => e.preventDefault();
        onmousedown = onmouseup = e => {
          buttons = (e.buttons & 1) | ((e.buttons & 2) << 1);
        };
        onmousemove = e => { dx += e.movementX; dy += e.movementY; };
        window.step = async frames => {
          const input = [frames, [...keys].join(',') || '-', dx, dy, buttons].join(' ');
          dx = dy = 0;
          const { state, bitmap } = await advance(input);
          screenImage.src = 'data:image/bmp;base64,' + bitmap;
          await screenImage.decode();
          return state;
        };
      </script>`);
    const step = frames => page.evaluate(count => window.step(count), frames);
    async function hold(frames, ...keys) {
      for (const key of keys) await page.keyboard.down(key);
      const state = await step(frames);
      for (const key of keys.reverse()) await page.keyboard.up(key);
      return state;
    }
    async function menu() {
      assert.equal((await hold(4, 'Escape')).mode, 2);
      assert.equal((await hold(6, 'h')).mode, 0);
    }

    // Frame counts use the bridge's fixed 24 fps clock.
    await step(20);
    const start = await hold(41, 'Enter');
    assert.equal(start.mode, 1);
    await hold(26,'w','d');
    await hold(8,'w');
    await step(9);
    const open=await hold(37,'j');
    assert.ok(open.trunk>.95);
    await page.screenshot({path:'.build/trunk.png'});
    assert.equal((await hold(145,'x')).mode,13);
    await page.screenshot({path:'.build/tape.png'});
    assert.equal((await hold(77,'Enter')).mode,14);
    await step(3);
    await hold(23,'Enter');
    assert.ok((await hold(30,'e')).driving);
    await hold(55,'w');
    await menu();
    await hold(20,'Enter');
    const moved = await hold(53, 'w', 'ShiftLeft');
    assert.ok(Math.hypot(moved.x - start.x, moved.z - start.z) > 1, 'Sprint moved the player');
    await hold(8, 'Space');
    assert.ok((await hold(1, 'z')).fallen);
    assert.ok((await step(35)).fallen);
    assert.ok(!(await hold(24, 'z')).fallen);
    await menu();

    assert.equal((await hold(1, 'p')).mode, 1);
    await page.mouse.down({ button: 'right' });
    const aim = await step(18);
    assert.ok(aim.aim > 0);
    await page.mouse.down({ button: 'left' });
    const fired = await step(8);
    assert.ok(fired.shots > aim.shots);
    await page.screenshot({ path: '.build/playwright.png' });
    await page.mouse.up({ button: 'left' });
    await page.mouse.up({ button: 'right' });
    const released = await step(13);
    assert.equal(released.shots, fired.shots);
    assert.ok(released.aim < aim.aim);
    await hold(44,'r');
    await hold(18,'5');
    await page.mouse.down({button:'left'});
    await step(1);
    await page.mouse.up({button:'left'});
    await step(25);
    await menu();
    await hold(19,'f');
    await hold(72,'w');
    await hold(29,'w','d');
    await hold(23,'s');
  } finally {
    game.stdin.end();
    const watchdog = setTimeout(() => game.kill(), 5000);
    await browser.close();
    await stopped;
    clearTimeout(watchdog);
  }
}

run().catch(error => { console.error(error); process.exitCode = 1; });
