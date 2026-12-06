
----
### Random Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2548.91 | 0.032398 | 1018.7ms | 8051 | 4890 | 4657.31 | 3012.28 | 0.192824 | 2.04531 | 8.86896 | 1.54204 | 0.00190834 | 3.77197e-05 | 1.48085e-05 | 1(Win) | true |
| simdjson (ondemand) | 2170.4 | 0.193868 | 1078.8ms | 8051 | 160 | 7525.79 | 3537.61 | 0.228445 | 2.3975 | 9.67644 | 1.5803 | 0.00471292 | 3.49335e-05 | 1.16445e-05 | 2(Loss) | true |
