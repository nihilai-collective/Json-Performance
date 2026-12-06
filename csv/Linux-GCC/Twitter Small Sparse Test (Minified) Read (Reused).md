
----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6469.8 | 0.130892 | 756.068ms | 2889 | 2560 | 795.386 | 425.85 | 0.318298 | 0.866523 | 3.47144 | 0.444098 | 0.000876979 | 3.21803e-05 | 3.38028e-06 | 1(Win) | true |
| simdjson (ondemand) | 5760.53 | 0.0326502 | 760.593ms | 2889 | 2560 | 62.4283 | 478.284 | 0.00163347 | 0.96831 | 3.89373 | 0.419522 | 0.000692011 | 2.24451e-05 | 4.8676e-06 | 2(Loss) | true |
