
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1840.62 | 0.135021 | 272.451ms | 5094 | 30 | 380.989 | 2639.33 | 0.151783 | 1.33062 | 1(Win) | true |
| Jsonifier (two-stage) | 1568.86 | 0.442062 | 321.194ms | 5094 | 640 | 119921 | 3096.53 | 0.928985 | 1.56364 | 2(Loss) | true |
| simdjson (reflection) | 1304.99 | 0.0984505 | 376.777ms | 5094 | 80 | 1074.56 | 3722.65 | 0.018129 | 1.88319 | 3(Loss) | true |
| Glaze | 1193.37 | 0.11732 | 415.211ms | 5094 | 30 | 684.282 | 4070.83 | 0.008189 | 2.06131 | 4(Loss) | true |
| simdjson (ondemand) | 1186.37 | 0.175529 | 410.259ms | 5094 | 2560 | 132255 | 4094.84 | 0.0201227 | 2.07266 | 5(Loss) | true |
