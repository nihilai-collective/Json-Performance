
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1782.08 | 0.178188 | 2901.9ms | 53331 | 1280 | 3.31033e+06 | 28539.9 | 0.356959 | 1.38783 | 1(Win) | true |
| Jsonifier (two-stage) | 1436.31 | 0.17582 | 3485.97ms | 53331 | 1280 | 4.96147e+06 | 35410.5 | 0.453529 | 1.72223 | 2(Loss) | true |
| Glaze | 1323.43 | 0.5103 | 3759.32ms | 53331 | 2560 | 9.84582e+07 | 38430.9 | 0.908238 | 1.86936 | 3(Loss) | true |
| simdjson (ondemand) | 916.67 | 0.391986 | 5508.26ms | 53331 | 320 | 1.51365e+07 | 55483.9 | 0.360867 | 2.69941 | 4(Loss) | true |
