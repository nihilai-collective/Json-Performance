
----
### Discord Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2950.45 | 0.0332332 | 3730.85ms | 83958 | 1280 | 104112 | 27137.7 | 0.0933411 | 1.7341 | 8.33109 | 1.50705 | 0.00215925 | 8.54222e-06 | 4.55957e-06 | 1(Win) | true |
| simdjson (ondemand) | 2176.7 | 0.102566 | 4688.47ms | 83958 | 4890 | 6.9606e+06 | 36784.4 | 0.0149438 | 2.33449 | 10.9533 | 1.71357 | 0.00416401 | 7.77241e-06 | 2.99838e-06 | 2(Loss) | true |
