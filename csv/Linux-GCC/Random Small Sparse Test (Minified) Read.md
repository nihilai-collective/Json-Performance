
----
### Random Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2925.37 | 0.0388642 | 883.506ms | 4926 | 4890 | 1904.74 | 1605.88 | 0.374299 | 1.78428 | 8.11206 | 1.45554 | 0.000651316 | 3.59098e-05 | 7.68013e-06 | 1(Win) | true |
| simdjson (ondemand) | 2147.81 | 0.0521739 | 937.956ms | 4926 | 2560 | 3333.82 | 2187.25 | 0.263186 | 2.41673 | 9.91535 | 1.63297 | 0.00219332 | 4.40107e-05 | 1.15776e-05 | 2(Loss) | true |
