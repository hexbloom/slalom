const game = {
    wasm: undefined,
    textDecoder: new TextDecoder(),
    keyboardInput: 0,
    pointerInput: 0,
    canvas: document.getElementById("canvas"),

    updatePointerInput: function(e) {
        let rect = game.canvas.getBoundingClientRect();
        let x = e.clientX - rect.left;

        game.pointerInput &= ~(INPUT_LEFT | INPUT_RIGHT);

        if (x < rect.width / 2) {
            game.pointerInput |= INPUT_LEFT;
        } else {
            game.pointerInput |= INPUT_RIGHT;
        }
    },

    resizeCanvas: function() {
        let rect = game.canvas.getBoundingClientRect();
        let width = Math.round(rect.width * window.devicePixelRatio);
        let height = Math.round(rect.height * window.devicePixelRatio);

        if (game.canvas.width !== width || game.canvas.height !== height) {
            game.canvas.width = width;
            game.canvas.height = height;
        }
    }
};

const env = {
    jsConsoleLog: function(level, msg, len) {
        const bytes = new Uint8Array(game.wasm.memory.buffer, msg, len);
        const txt = game.textDecoder.decode(bytes);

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
    },

    jsGetInputMask: function() {
        return game.keyboardInput | game.pointerInput;
    }
};

const INPUT_LEFT = 1 << 0;
const INPUT_RIGHT = 1 << 1;

window.addEventListener("keydown", function (e) {
    if (e.key === "ArrowLeft") {
        game.keyboardInput |= INPUT_LEFT;
    }

    if (e.key === "ArrowRight") {
        game.keyboardInput |= INPUT_RIGHT;
    }
});

window.addEventListener("keyup", function (e) {
    if (e.key === "ArrowLeft") {
        game.keyboardInput &= ~INPUT_LEFT;
    }

    if (e.key === "ArrowRight") {
        game.keyboardInput &= ~INPUT_RIGHT;
    }
});

game.canvas.addEventListener("pointerup", function () {
    game.pointerInput &= ~(INPUT_LEFT | INPUT_RIGHT);
});

game.canvas.addEventListener("pointercancel", function () {
    game.pointerInput &= ~(INPUT_LEFT | INPUT_RIGHT);
});

game.canvas.addEventListener("pointerdown", function (e) {
    game.updatePointerInput(e);
});

game.canvas.addEventListener("pointermove", function (e) {
    if (e.buttons) {
        game.updatePointerInput(e);
    }
});

window.addEventListener("resize", game.resizeCanvas);

const RESULT_SUCCESS = 1;
const RESULT_FAILURE = 0;

async function main() {
    const result = await WebAssembly.instantiateStreaming(fetch("game.wasm"), { env });
    game.wasm = result.instance.exports;

    game.resizeCanvas();

    if (game.wasm.initGame() == RESULT_FAILURE) {
        return;
    }
    
    function frame(time) {
        if (game.wasm.updateGame(time) == RESULT_FAILURE) {
            return;
        }
        requestAnimationFrame(frame);
    }

    requestAnimationFrame(frame);
};

main();
