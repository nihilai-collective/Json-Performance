
----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13898.8 | 0.0980223 | 1148.43ms | 58581 | 40 | 620.969 | 4019.57 | 0.0101597 | 0.367721 | 1.09332 | 0.165327 | 3.49943e-05 | 6.82815e-06 | 2.1338e-06 | 1(Win) | true |
| simdjson (reflection) | 11586.8 | 0.0684975 | 1227.81ms | 58581 | 4890 | 53339 | 4821.62 | 0.0159931 | 0.436542 | 1.47317 | 0.205545 | 3.42176e-05 | 9.4498e-06 | 3.81553e-06 | 2(Loss) | true |
| Glaze | 8624.28 | 0.130381 | 1398.01ms | 58581 | 1280 | 91307.7 | 6477.9 | 0.117257 | 0.589881 | 2.36218 | 0.354176 | 3.26871e-05 | 1.18159e-05 | 6.22802e-06 | 3(Loss) | true |
