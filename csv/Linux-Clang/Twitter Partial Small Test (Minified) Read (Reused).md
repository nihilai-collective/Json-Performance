
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8016.92 | 0.0857097 | 37.6762ms | 2889 | 320 | 27.7645 | 343.669 | 0.0617946 | 0.286052 | 1(Win) | true |
| Jsonifier (two-stage) | 7786.84 | 0.0428445 | 37.6383ms | 2889 | 1280 | 29.4152 | 353.823 | 0.197344 | 0.294603 | 2(Loss) | true |
| simdjson (ondemand) | 6569.69 | 0.176909 | 44.5357ms | 2889 | 80 | 44.0348 | 419.375 | 0.173176 | 0.351536 | 3(Loss) | true |
| Glaze | 3302.61 | 0.0704244 | 86.9853ms | 2889 | 160 | 55.2263 | 834.237 | 0.0584708 | 0.725675 | 4(Loss) | true |
