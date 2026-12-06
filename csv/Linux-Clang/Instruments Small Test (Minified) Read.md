
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3243.76 | 0.104969 | 144.922ms | 4669 | 30 | 62.2862 | 1372.7 | 0.242242 | 0.748783 | 1(Win) | true |
| Jsonifier (two-stage) | 2361.55 | 0.132591 | 188.046ms | 4669 | 30 | 187.5 | 1885.5 | 0.176476 | 1.0326 | 2(Loss) | true |
| Glaze | 1608.27 | 0.062511 | 285.466ms | 4669 | 80 | 239.626 | 2768.64 | 0.000451488 | 1.5248 | 3(Loss) | true |
| simdjson (ondemand) | 612.887 | 0.0612253 | 730.087ms | 4669 | 30 | 593.568 | 7265.13 | 0.248835 | 4.02464 | 4(Loss) | true |
