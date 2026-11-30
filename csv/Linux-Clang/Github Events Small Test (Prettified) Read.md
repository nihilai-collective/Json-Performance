
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1509.9 | 0.0985873 | 856.355ms | 2158 | 320 | 577.827 | 1363.02 | 0.000229269 | 3.5134 | 12.1149 | 2.32994 | 0.00130329 | 9.99189e-05 | 6.22683e-05 | 1(Win) | true |
| simdjson (ondemand) | 1505.47 | 0.0738724 | 854.861ms | 2158 | 1280 | 1305.36 | 1367.03 | 0.154237 | 3.50329 | 13.2688 | 2.26367 | 0.00113821 | 4.74253e-05 | 5.43038e-06 | 2(Loss) | true |
