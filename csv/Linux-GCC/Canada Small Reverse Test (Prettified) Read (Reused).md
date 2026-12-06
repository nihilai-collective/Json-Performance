
----
### Canada Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2052.68 | 0.0578439 | 1347.17ms | 11579 | 1280 | 12394.4 | 5379.61 | 0.000537333 | 2.52959 | 11.6199 | 2.17566 | 0.0013335 | 2.50993e-05 | 5.53265e-06 | 1(Win) | true |
| simdjson (ondemand) | 1946.06 | 0.0533909 | 1387.58ms | 11579 | 1280 | 11748.3 | 5674.34 | 0.0540519 | 2.66392 | 13.3272 | 2.29519 | 0.00132743 | 2.42897e-05 | 6.13989e-06 | 2(Loss) | true |
