
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1525.43 | 0.391803 | 312.501ms | 4669 | 2560 | 334841 | 2918.98 | 0.440872 | 1.60618 | 1(Win) | true |
| Jsonifier (two-stage) | 1092.52 | 0.0835434 | 439.894ms | 4669 | 160 | 1854.95 | 4075.62 | 0.41234 | 2.24656 | 2(Loss) | true |
| Glaze | 947.384 | 0.152365 | 503.812ms | 4669 | 40 | 2051.28 | 4700 | 0.494001 | 2.59888 | 3(Loss) | true |
| simdjson (ondemand) | 817.11 | 0.26936 | 566.934ms | 4669 | 2560 | 551559 | 5449.34 | 0.330111 | 3.01273 | 4(Loss) | true |
