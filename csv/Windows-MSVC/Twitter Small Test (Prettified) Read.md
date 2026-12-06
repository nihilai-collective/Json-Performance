
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 1523.58 | 0.352649 | 241.552ms | 3808 | 2560 | 180880 | 2383.59 | 0.0360668 | 1.60401 | 1(Win) | true |
| Jsonifier | 1476.26 | 0.369804 | 258.633ms | 3808 | 30 | 2482.76 | 2460 | 0 | 1.66073 | 2(Loss) | true |
| Jsonifier (two-stage) | 1442.54 | 0.220925 | 263.168ms | 3808 | 80 | 2474.68 | 2517.5 | 0.0992063 | 1.69439 | 3(Loss) | true |
| Glaze | 1355.7 | 0.13802 | 278.842ms | 3808 | 160 | 2187.11 | 2678.75 | 0.187003 | 1.8044 | 4(Loss) | true |
