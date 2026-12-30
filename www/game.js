const RESULT_FAILURE = 0;
const RESULT_SUCCESS = 1;
const INPUT_LEFT = 1 << 0;
const INPUT_RIGHT = 1 << 1;
const GFX_INVALID_HANDLE = 0;
const LogLevel = {
    Debug: 0,
    Info: 1,
    Warn: 2,
    Err: 3,
};

const game = {
    wasm: null,
    textDecoder: new TextDecoder(),
    keyboardInput: 0,
    pointerInput: 0,
    canvas: null,
    gl: null,
    shaders: [null],
    programs: [null],
    buffers: [null],
    hasErr: false,

    bootstrap: function() {
        game.canvas = document.getElementById("canvas");
        if (!game.canvas) {
            console.error("failed to get canvas!");
            return RESULT_FAILURE;
        }
        game.gl = game.canvas.getContext("webgl2");
        if (!game.gl) {
            console.error("webgl2 is not supported!");
            return RESULT_FAILURE;
        }

        game.resizeCanvas();
        game.gl.enable(game.gl.DEPTH_TEST);
        game.gl.depthFunc(game.gl.LEQUAL);
        game.gl.clearDepth(1.0);

        window.addEventListener("keydown", game.keyDown);
        window.addEventListener("keyup", game.keyUp);
        window.addEventListener("resize", game.resizeCanvas);
        window.addEventListener("blur", game.windowLostFocus);
        game.canvas.addEventListener("pointerup", game.pointerUp);
        game.canvas.addEventListener("pointerdown", game.pointerDown);
        game.canvas.addEventListener("pointermove", game.pointerMove);
        game.canvas.addEventListener("pointercancel", game.pointerCancel);

        return RESULT_SUCCESS;
    },

    consoleLog: function(level, msgPtr, msgLen) {
        const msg = game.getNativeString(msgPtr, msgLen);
        const LOG_FN = [console.debug, console.info, console.warn, console.error];
        LOG_FN[level](msg);
    },

    getTime: function() {
        return performance.now() * 0.001;
    },

    getInputMask: function() {
        return game.keyboardInput | game.pointerInput;
    },

    clearColor: function(r, g, b, a) {
        game.gl.clearColor(r, g, b, a);
    },

    clear: function() {
        game.gl.clear(game.gl.COLOR_BUFFER_BIT | game.gl.DEPTH_BUFFER_BIT);
    },

    getAspectRatio: function() {
        return game.canvas.width / game.canvas.height;
    },

    createShader: function(gameShaderType, srcPtr, srcLen) {
        let gl = game.gl;  

        const glShaderTypes = [gl.VERTEX_SHADER, gl.FRAGMENT_SHADER];
        let shader = gl.createShader(glShaderTypes[gameShaderType]);

        gl.shaderSource(shader, game.getNativeString(srcPtr, srcLen));
        gl.compileShader(shader);

        if (!gl.getShaderParameter(shader, gl.COMPILE_STATUS)) {
            game.logErr(gl.getShaderInfoLog(shader));
            gl.deleteShader(shader);
            return GFX_INVALID_HANDLE;
        }

        let handle = game.shaders.length;
        game.shaders.push(shader);

        return handle;
    },

    createProgram: function(vertShaderHandle, fragShaderHandle) {
        let gl = game.gl;

        let program = gl.createProgram();

        gl.attachShader(program, game.shaders[vertShaderHandle]);
        gl.attachShader(program, game.shaders[fragShaderHandle]);
        gl.linkProgram(program);

        if (!gl.getProgramParameter(program, gl.LINK_STATUS)) {
            game.logErr(gl.getProgramInfoLog(program));
            gl.deleteProgram(program);
            return GFX_INVALID_HANDLE;
        }

        let handle = game.programs.length;
        game.programs.push(program);

        return handle;
    },

    createBuffer: function(ptr, len) {
        let gl = game.gl;

        let buffer = gl.createBuffer();
        let vao = gl.createVertexArray();

        gl.bindVertexArray(vao);
        gl.bindBuffer(gl.ARRAY_BUFFER, buffer);

        let data = new Float32Array(game.wasm.memory.buffer, ptr, len);
        gl.bufferData(gl.ARRAY_BUFFER, data, gl.STATIC_DRAW);

        gl.enableVertexAttribArray(0);
        gl.vertexAttribPointer(0, 3, gl.FLOAT, false, 0, 0);

        gl.bindVertexArray(null);

        let handle = game.buffers.length;
        game.buffers.push({ buffer: buffer, vao: vao });

        return handle;
    },

    draw: function(programHandle, bufferHandle, vertCount) {
        let gl = game.gl;

        let program = game.programs[programHandle];
        let buffer = game.buffers[bufferHandle];

        gl.useProgram(program);
        gl.bindVertexArray(buffer.vao);

        gl.drawArrays(gl.TRIANGLES, 0, vertCount);

        gl.bindVertexArray(null);
        gl.useProgram(null);
    },

    setUniformMat4: function(programHandle, namePtr, nameLen, dataPtr) {
        let gl = game.gl;
        let program = game.programs[programHandle];

        let name = game.getNativeString(namePtr, nameLen);
        let location = gl.getUniformLocation(program, name);
        if (location === null) {
            game.logErr("failed to find uniform location for " + name);
            return;
        }

        let matrix = new Float32Array(game.wasm.memory.buffer, dataPtr, 16);

        gl.useProgram(program);
        gl.uniformMatrix4fv(location, false, matrix);
    },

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

        if (game.canvas !== null && (game.canvas.width !== width || game.canvas.height !== height)) {
            game.canvas.width = width;
            game.canvas.height = height;
        }

        if (game.gl !== null) {
            game.gl.viewport(0, 0, width, height);
        }
    },

    windowLostFocus: function() {
        game.keyboardInput = 0;
        game.pointerInput = 0;
    },

    getNativeString: function(ptr, len) {
        return game.textDecoder.decode(new Uint8Array(game.wasm.memory.buffer, ptr, len));
    },

    logErr: function(msg) {
        console.error(msg);
        game.hasErr = true;
    },
};

async function main() {
    const result = await WebAssembly.instantiateStreaming(fetch("game.wasm"), { env: game });
    game.wasm = result.instance.exports;

    if (game.wasm.init() == RESULT_FAILURE || game.hasErr) {
        return;
    }
    
    function frame(time) {
        if (game.wasm.update() == RESULT_FAILURE || game.hasErr) {
            return;
        }
        requestAnimationFrame(frame);
    }

    requestAnimationFrame(frame);
};

main();
