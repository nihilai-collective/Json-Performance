
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 793.408 | 0.30449 | 6864.74ms | 1834197 | 30 | 1.35197e+09 | 2.2047e+06 | 0.621437 | 3.12053 | 1(Win) | true |
| Jsonifier (two-stage) | 751.074 | 0.143028 | 7366.78ms | 1834197 | 160 | 1.77538e+09 | 2.32897e+06 | 0.349552 | 3.2964 | 2(Loss) | true |
| Glaze | 685.419 | 0.137124 | 8281.7ms | 1834197 | 30 | 3.67389e+08 | 2.55206e+06 | 0.321834 | 3.61215 | 3(Loss) | true |
| simdjson (ondemand) | 602.899 | 0.140247 | 9133.77ms | 1834197 | 40 | 6.62297e+08 | 2.90136e+06 | 0.922859 | 4.10657 | 4(Loss) | true |
