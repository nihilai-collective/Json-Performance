
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1258.32 | 0.263773 | 846.756ms | 1691 | 640 | 7313.82 | 1281.6 | 0.626414 | 4.18284 | 14.5789 | 2.84743 | 0.00061539 | 7.20727e-05 | 6.46807e-06 | 1(Win) | true |
| simdjson (ondemand) | 1189.74 | 0.0605484 | 857.116ms | 1691 | 4890 | 3293.79 | 1355.47 | 0.049614 | 4.4109 | 16.7907 | 2.9042 | 0.000614223 | 0.000117789 | 3.68848e-05 | 2(Loss) | true |
