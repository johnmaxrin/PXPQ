const { Worker, isMainThread, parentPort, workerData } = require('worker_threads');
const { performance } = require('perf_hooks');

const patterns = [/a.*/, /^b.*/, /[0-9]+/, /hello/, /c+d+/];
const texts = ["aaaaaaaa", "bcdxyz", "123456", "hello world", "ccddee"];
const numThreads = 10;
const iterations = 10000000;

if (isMainThread) {
    const start = performance.now();
    let workers = [];

    for (let i = 0; i < numThreads; i++) {
        workers.push(new Promise((resolve) => {
            const worker = new Worker(__filename, {
                workerData: { patterns: patterns.map(p => p.source), texts }
            });
            worker.on('message', resolve);
            worker.on('error', (err) => console.error("Worker error:", err));
        }));
    }

    Promise.all(workers).then(() => {
        const end = performance.now();
        console.log(`Time taken: ${(end - start) / 1000} seconds`);
    });
} else {
    const regexes = workerData.patterns.map(p => new RegExp(p));
    let count = 0;

    for (let i = 0; i < iterations; i++) {
        const pattern = regexes[i % regexes.length];
        const text = workerData.texts[i % workerData.texts.length];
        if (pattern.test(text)) {
            count++;
        }
    }

    parentPort.postMessage(count);
}

