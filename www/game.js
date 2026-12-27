const INPUT_LEFT = 1 << 0;
const INPUT_RIGHT = 1 << 1;

const game = {
    wasm: undefined,
    textDecoder: new TextDecoder(),
    keyboardInput: 0,
    pointerInput: 0,
    canvas: document.getElementById("canvas"),

    keyDown: function(e) {
        if (e.key === "ArrowLeft") {
            game.keyboardInput |= INPUT_LEFT;
        }

        if (e.key === "ArrowRight") {
            game.keyboardInput |= INPUT_RIGHT;
        }
    },

    keyUp: function(e) {
        if (e.key === "ArrowLeft") {
            game.keyboardInput &= ~INPUT_LEFT;
        }

        if (e.key === "ArrowRight") {
            game.keyboardInput &= ~INPUT_RIGHT;
        }
    },

    setPointerInput: function(e) {
        let rect = game.canvas.getBoundingClientRect();
        let x = e.clientX - rect.left;

        game.pointerInput &= ~(INPUT_LEFT | INPUT_RIGHT);

        if (x < rect.width / 2) {
            game.pointerInput |= INPUT_LEFT;
        } else {
            game.pointerInput |= INPUT_RIGHT;
        }
    },

    pointerUp: function() {
        game.pointerInput &= ~(INPUT_LEFT | INPUT_RIGHT);
    },

    pointerDown: function(e) {
        game.setPointerInput(e);
    },

    pointerMove: function(e) {
        if (e.buttons) {
            game.setPointerInput(e);
        }
    },

    pointerCancel: function() {
        game.pointerInput &= ~(INPUT_LEFT | INPUT_RIGHT);
    },

    resizeCanvas: function() {
        let rect = game.canvas.getBoundingClientRect();
        let width = Math.round(rect.width * window.devicePixelRatio);
        let height = Math.round(rect.height * window.devicePixelRatio);

        if (game.canvas.width !== width || game.canvas.height !== height) {
            game.canvas.width = width;
            game.canvas.height = height;
        }
    },

    windowLostFocus: function() {
        game.keyboardInput = 0;
        game.pointerInput = 0;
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

async function main() {
    const result = await WebAssembly.instantiateStreaming(fetch("game.wasm"), { env });
    game.wasm = result.instance.exports;

    window.addEventListener("keydown", game.keyDown);
    window.addEventListener("keyup", game.keyUp);
    window.addEventListener("resize", game.resizeCanvas);
    window.addEventListener("blur", game.windowLostFocus);
    game.canvas.addEventListener("pointerup", game.pointerUp);
    game.canvas.addEventListener("pointerdown", game.pointerDown);
    game.canvas.addEventListener("pointermove", game.pointerMove);
    game.canvas.addEventListener("pointercancel", game.pointerCancel);

    game.resizeCanvas();

    const GAME_RESULT_FAILURE = 0;

    if (game.wasm.initGame() == GAME_RESULT_FAILURE) {
        return;
    }
    
    function frame(time) {
        if (game.wasm.updateGame(time) == GAME_RESULT_FAILURE) {
            return;
        }
        requestAnimationFrame(frame);
    }

    requestAnimationFrame(frame);
};

main();
