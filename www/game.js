const canvas = document.getElementById("game");

var env = {
    jsConsoleLog: function(val) {
        console.log(val);
    }
};


async function main() {
    const wasm = await WebAssembly.instantiateStreaming(fetch("game.wasm"), { env });
    console.log("WASM loaded:", wasm.instance);
};

main();
