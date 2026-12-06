
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2604.64 | 0.0969735 | 300.864ms | 8051 | 40 | 326.866 | 2947.82 | 0.143685 | 0.941604 | 1(Win) | true |
| Jsonifier (two-stage) | 2374.09 | 0.169043 | 330.504ms | 8051 | 30 | 896.645 | 3234.1 | 0.329758 | 1.03362 | 2(Loss) | true |
| Glaze | 1603.58 | 0.085463 | 478.555ms | 8051 | 30 | 502.34 | 4788.07 | 0.236834 | 1.53493 | 3(Loss) | true |
| simdjson (ondemand) | 1301.26 | 0.417162 | 599.321ms | 8051 | 320 | 193878 | 5900.44 | 0.139783 | 1.89392 | 4(Loss) | true |
