
----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8713.23 | 0.049737 | 4745.47ms | 360584 | 1280 | 493201 | 39466.4 | 0.0278957 | 0.579559 | 2.91504 | 0.345093 | 0.000873592 | 1.65963e-06 | 8.12484e-07 | 1(Win) | true |
| simdjson (ondemand) | 7646.16 | 0.036625 | 5306.25ms | 360584 | 160 | 43411.2 | 44974.2 | 0.0188684 | 0.661535 | 3.24662 | 0.324221 | 0.0009668 | 6.41321e-07 | 5.1999e-08 | 2(Loss) | true |
