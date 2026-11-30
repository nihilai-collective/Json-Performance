
----
### Github Events Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 957.624 | 0.0684023 | 887.818ms | 1691 | 2560 | 3396.87 | 1684.03 | 0.155403 | 5.46997 | 19.8557 | 4.08693 | 0.000709177 | 0.000112267 | 4.25044e-05 | 1(Win) | true |
| simdjson (ondemand) | 701.977 | 0.087115 | 950.38ms | 1691 | 1280 | 5126.7 | 2297.32 | 0.0234704 | 7.39131 | 29.9935 | 5.36546 | 0.00156804 | 0.000170942 | 7.11487e-05 | 2(Loss) | true |
