const RESULT_SUCCESS = 1;
const RESULT_FAILURE = 0;

let wasm = undefined;
const textDecoder = new TextDecoder();

var env = {
    jsConsoleLog: function(level, msg, len) {
        const bytes = new Uint8Array(wasm.memory.buffer, msg, len);
        const txt = textDecoder.decode(bytes);

        switch (level) {
            case 0:
                console.debug(txt);
                break;
            case 1: 
                console.info(txt);
                break;
            case 2:
                console.warn(txt);
                break;
            case 3:
                console.error(txt);
                break;
            default:
                console.log(txt);
                break;
        }
    },
    jsGetTime: function() {
        return performance.now() * 0.001;
    }
};

async function main() {
    const result = await WebAssembly.instantiateStreaming(fetch("game.wasm"), { env });
    wasm = result.instance.exports;

    if (wasm.initGame() == RESULT_FAILURE) {
        return;
    }
    
    function frame(time) {
        if (wasm.updateGame(time) == RESULT_FAILURE) {
            return;
        }
        requestAnimationFrame(frame);
    }

    requestAnimationFrame(frame);
};

main();
