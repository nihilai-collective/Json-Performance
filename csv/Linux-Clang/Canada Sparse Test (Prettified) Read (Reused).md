
----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 11953.9 | 0.0920829 | 5555.33ms | 5373214 | 640 | 9.97204e+07 | 428670 | 0.0137448 | 0.422821 | 1.91012 | 0.193727 | 0.000935086 | 0.0391476 | 3.21473e-06 | 1(Win) | true |
| simdjson (ondemand) | 10737.8 | 0.0707409 | 6162.47ms | 5373214 | 320 | 3.64697e+07 | 477222 | 0.0781333 | 0.470026 | 2.15664 | 0.197928 | 0.00094935 | 0.0392286 | 1.13875e-06 | 2(Loss) | true |
