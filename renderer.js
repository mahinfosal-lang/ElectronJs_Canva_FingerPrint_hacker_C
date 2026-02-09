const fingerprint = require('./build/Release/fpaddon');

const canvas = fingerprint.getCanvasFingerprint();

console.log(canvas);
