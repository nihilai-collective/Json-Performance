
----
### Random Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3208.44 | 0.194456 | 877.236ms | 4926 | 30 | 243.2 | 1464.2 | 0.122783 | 1.6197 | 7.54689 | 1.3175 | 0.00140073 | 6.76682e-06 | 6.76682e-06 | 1(Win) | true |
| simdjson (ondemand) | 2302.77 | 0.0689434 | 935.76ms | 4926 | 2560 | 5064.23 | 2040.06 | 0.175547 | 2.24864 | 9.34409 | 1.49391 | 0.0025692 | 3.06886e-05 | 4.28213e-06 | 2(Loss) | true |
