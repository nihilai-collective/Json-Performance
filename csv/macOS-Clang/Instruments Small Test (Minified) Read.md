
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2291.74 | 0.308848 | 187.777ms | 4669 | 4890 | 176083 | 1942.94 | 0.869481 | 1(Win) | true |
| Jsonifier (two-stage) | 1579.38 | 0.30175 | 294.012ms | 4669 | 2560 | 185272 | 2819.28 | 1.12259 | 2(Loss) | true |
| Glaze | 1295.96 | 0.457779 | 382.149ms | 4669 | 640 | 158327 | 3435.83 | 0.266885 | 3(Loss) | true |
| simdjson (ondemand) | 529.62 | 0.3645 | 812.413ms | 4669 | 1280 | 1.20205e+06 | 8407.35 | 0.0898145 | 4(Loss) | true |
