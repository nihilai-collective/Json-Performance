
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3276.4 | 0.613479 | 250.26ms | 7932 | 1280 | 256792 | 2308.8 | 0.172951 | 1(Win) | true |
| Jsonifier (two-stage) | 2896.15 | 0.289228 | 276.198ms | 7932 | 4890 | 279071 | 2611.93 | 0.216499 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 2217.56 | 1.1932 | 412.029ms | 7932 | 160 | 265070 | 3411.2 | 0.28222 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2187.99 | 0.316462 | 363.89ms | 7932 | 2560 | 306448 | 3457.3 | 0.0144642 | 3(Tie) | true |
| simdjson (ondemand) | 1934.98 | 0.17394 | 433.621ms | 7932 | 4890 | 226112 | 3909.37 | 1.60267 | 5(Loss) | true |
