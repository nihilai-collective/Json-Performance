
----
### Random Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4116.26 | 0.0682111 | 920.793ms | 8150 | 160 | 265.424 | 1888.23 | 0.0618583 | 1.27957 | 5.51252 | 0.903067 | 0.00159356 | 1.15031e-05 | 3.83436e-06 | 1(Win) | true |
| simdjson (ondemand) | 3617.94 | 0.0717251 | 943.413ms | 8150 | 160 | 379.887 | 2148.31 | 0.0322825 | 1.45093 | 6.20074 | 0.88908 | 0.00185276 | 1.22699e-05 | 2.30061e-06 | 2(Loss) | true |
