mainDebug:
	emcc -O2 -s STANDALONE_WASM=1 -s ERROR_ON_UNDEFINED_SYMBOLS=0 -s EXPORTED_FUNCTIONS='["_parser", "_lexer"]' -Wl,--no-entry -o main.wasm main.c lib/lexer.c lib/common.c lib/math.c
mainProd:
	# Check optimizations types
	emcc -O3 -s STANDALONE_WASM=1 -s EXPORTED_FUNCTIONS='["_parser", "_lexer"]' -Wl,--no-entry -o main.wasm main.c