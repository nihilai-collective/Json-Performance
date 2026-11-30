
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3034.47 | 0.0658658 | 249.831ms | 7932 | 80 | 215.68 | 2492.88 | 0.224139 | 0.806795 | 1(Win) | true |
| Jsonifier (two-stage) | 2912.04 | 0.0468021 | 262.106ms | 7932 | 160 | 236.495 | 2597.68 | 0.183432 | 0.840864 | 2(Loss) | true |
| simdjson (reflection) | 2418.8 | 0.112947 | 320.182ms | 7932 | 30 | 374.317 | 3127.4 | 0.159622 | 1.01438 | 3(Loss) | true |
| Glaze | 1991.88 | 0.102108 | 379.664ms | 7932 | 30 | 451.114 | 3797.7 | 0.0526912 | 1.23366 | 4(Loss) | true |
| simdjson (ondemand) | 1696.74 | 0.0750582 | 459.96ms | 7932 | 160 | 1791.63 | 4458.27 | 0.022856 | 1.45034 | 5(Loss) | true |
