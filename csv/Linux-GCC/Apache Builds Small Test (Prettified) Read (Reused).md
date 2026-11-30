
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2923.93 | 0.0671237 | 846.787ms | 3370 | 2560 | 1393.53 | 1099.16 | 0.595573 | 1.79342 | 6.99288 | 1.16706 | 0.000603904 | 6.83884e-05 | 1.84301e-05 | 1(Win) | true |
| simdjson (ondemand) | 2336.78 | 0.0617924 | 873.848ms | 3370 | 320 | 231.124 | 1375.35 | 0.20651 | 2.23099 | 8.04006 | 1.36884 | 0.00167841 | 5.93472e-05 | 1.11276e-05 | 2(Loss) | true |
