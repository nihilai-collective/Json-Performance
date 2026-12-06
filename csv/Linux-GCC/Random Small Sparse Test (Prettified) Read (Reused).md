
----
### Random Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3789.44 | 0.0525357 | 952.572ms | 8051 | 2560 | 2900.67 | 2026.16 | 0.0320906 | 1.37737 | 6.12148 | 0.931686 | 0.00109395 | 1.97957e-05 | 2.52298e-06 | 1(Win) | true |
| simdjson (ondemand) | 3408.22 | 0.170455 | 981.513ms | 8051 | 30 | 442.372 | 2252.8 | 0.0650618 | 1.53929 | 6.38355 | 0.875295 | 0.0015733 | 8.69457e-05 | 5.79638e-05 | 2(Loss) | true |
