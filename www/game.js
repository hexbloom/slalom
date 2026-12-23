const canvas = document.getElementById("gameCanvas");

var env = {
    jsConsoleLog: function(val) {
        console.log(val);
    }
};

async function main() {
    const wasm = await WebAssembly.instantiateStreaming(fetch("game.wasm"), { env });

    const game = wasm.instance.exports;
    game.init(); 
    
    function frame(time) {
        game.update(time);
        requestAnimationFrame(frame);
    }

    requestAnimationFrame(frame);
};

main();
