
----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10797.2 | 0.0506503 | 879.758ms | 18245 | 4890 | 3257.92 | 1611.51 | 0.019999 | 0.48202 | 2.41551 | 0.280954 | 0.000153243 | 6.11984e-06 | 7.06135e-07 | 1(Win) | true |
| simdjson (ondemand) | 8613.47 | 0.092838 | 918.591ms | 18245 | 30 | 105.513 | 2020.07 | 0.196749 | 0.599998 | 2.80066 | 0.284352 | 0.000261259 | 3.65397e-06 | 0 | 2(Loss) | true |
