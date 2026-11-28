const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");
const assert = require("node:assert/strict");
const test = require("node:test");

const read = (name) => fs.readFileSync(path.join(__dirname, "../dashboard", name), "utf8");
const script = (html) => [...html.matchAll(/<script>([\s\S]*?)<\/script>/g)][0][1];

test("historical export preserves the JavaScript syntax fault", () => {
  assert.throws(() => new vm.Script(script(read("recovered.html.txt"))), SyntaxError);
});

test("offline chart and mode controls run without network or hardware", () => {
  const html = read("demo.html");
  const elements = Object.fromEntries([...html.matchAll(/id="([^"]+)"/g)].map(([, id]) => [id, {
    innerText: "", style: {}, classList: { add() {}, remove() {} },
    getContext: () => ({ fillText() {}, beginPath() {}, moveTo() {}, lineTo() {}, stroke() {} })
  }]));
  const timers = new Map();
  let time = 1000;
  const context = {
    document: { getElementById: (id) => elements[id] }, window: {},
    setInterval: (fn, ms) => { timers.set(ms, fn); return ms; },
    clearInterval: (id) => timers.delete(id),
    Date: class extends Date { static now() { return time; } },
    console: { log() {} }
  };
  assert.doesNotMatch(html, /https?:|fetch\(|<iframe/i);
  vm.runInNewContext(script(html), context);
  context.window.manualSetLeak();
  assert.equal(elements.hostelVal.innerText, "20% (REDUCED)");
  assert.equal(elements.leakIncidents.innerText, 1);
  context.window.manualSetLeak();
  assert.equal(elements.leakIncidents.innerText, 1);
  time += 12_000;
  context.window.manualSetNormal();
  assert.equal(elements.hostelVal.innerText, "40%");
  assert.equal(elements.waterSaved.innerText, "10");
  assert.equal(elements.moneySaved.innerText, "5");
  assert.equal(elements.pipeHealth.innerText, 95);
  timers.get(10_000)();
  assert.equal(elements.leakIncidents.innerText, 2);
  assert.equal(elements.anomalyStatusText.innerText, "SIMULATED LEAK MODE");
});

