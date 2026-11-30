
----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6322.2 | 0.11408 | 753.23ms | 2821 | 1280 | 301.645 | 425.534 | 0.0506973 | 0.89294 | 3.60759 | 0.4743 | 0.000453906 | 4.48644e-05 | 1.74473e-05 | 1(Win) | true |
| simdjson (ondemand) | 5354.45 | 0.0931893 | 767.233ms | 2821 | 4890 | 1072.06 | 502.445 | 0.10948 | 1.03389 | 4.13754 | 0.452323 | 0.00082568 | 5.26289e-05 | 1.95727e-05 | 2(Loss) | true |
