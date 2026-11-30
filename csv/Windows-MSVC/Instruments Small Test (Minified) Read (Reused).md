
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1452.76 | 0.249188 | 349.142ms | 4669 | 40 | 2333.33 | 3065 | 0.054407 | 1.68619 | 1(Win) | true |
| Jsonifier (two-stage) | 1023.61 | 0.0911554 | 473.173ms | 4669 | 160 | 2515.72 | 4350 | 0.172117 | 2.40096 | 2(Loss) | true |
| simdjson (ondemand) | 742.118 | 0.103362 | 610.176ms | 4669 | 40 | 1538.46 | 6000 | 0.222717 | 3.31501 | 3(Loss) | true |
| Glaze | 603.143 | 0.13583 | 528.17ms | 4669 | 80 | 8044.3 | 7382.5 | 0.922761 | 4.08314 | 4(Loss) | true |
