
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2855.82 | 0.27448 | 164.946ms | 4669 | 4890 | 89560.3 | 1559.17 | 0.462247 | 0.851257 | 1(Win) | true |
| Jsonifier (two-stage) | 2400.21 | 0.2227 | 195.694ms | 4669 | 30 | 512.051 | 1855.13 | 0.0215571 | 1.01535 | 2(Loss) | true |
| Glaze | 1643.83 | 0.265386 | 277.038ms | 4669 | 4890 | 252698 | 2708.74 | 0.0351583 | 1.49056 | 3(Loss) | true |
| simdjson (ondemand) | 613.544 | 0.319644 | 746.617ms | 4669 | 320 | 172203 | 7257.36 | 0.00973245 | 4.01929 | 4(Loss) | true |
