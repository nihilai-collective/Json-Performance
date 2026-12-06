
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1337.72 | 0.180993 | 259.046ms | 3370 | 80 | 1512.66 | 2402.5 | 0.417973 | 1.82415 | 1(Win) | true |
| Jsonifier (two-stage) | 1245.99 | 0.154101 | 274.225ms | 3370 | 160 | 2527.91 | 2579.38 | 0.169903 | 1.95984 | 2(Loss) | true |
| Glaze | 1058.07 | 0.255216 | 320.683ms | 3370 | 40 | 2403.85 | 3037.5 | 0.35793 | 2.31801 | 3(Loss) | true |
| simdjson (ondemand) | 926.191 | 0.119304 | 355.062ms | 3370 | 160 | 2742.14 | 3470 | 0.036036 | 2.64494 | 4(Loss) | true |
