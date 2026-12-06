
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2107.07 | 0.158162 | 2932.96ms | 65103 | 1280 | 2.7801e+06 | 29466 | 0.163126 | 1.17369 | 1(Win) | true |
| Jsonifier (two-stage) | 1743.19 | 0.329251 | 3548.3ms | 65103 | 160 | 2.20032e+06 | 35616.9 | 0.236453 | 1.41888 | 2(Loss) | true |
| Glaze | 1505.87 | 0.11171 | 4129.85ms | 65103 | 1280 | 2.71532e+06 | 41230 | 0.119574 | 1.64302 | 3(Loss) | true |
| simdjson (ondemand) | 1189.72 | 0.203113 | 5061.7ms | 65103 | 320 | 3.59533e+06 | 52186.3 | 0.0615144 | 2.07985 | 4(Loss) | true |
