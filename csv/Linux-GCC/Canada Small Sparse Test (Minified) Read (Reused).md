
----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8055.51 | 0.0420786 | 767.954ms | 4630 | 1280 | 68.0941 | 548.136 | 0.00570082 | 0.685433 | 3.49611 | 0.485529 | 0.000431965 | 1.82235e-05 | 2.02484e-06 | 1(Win) | true |
| simdjson (ondemand) | 5876.09 | 0.357344 | 785.35ms | 4630 | 80 | 576.831 | 751.438 | 0.567117 | 0.923947 | 4.07754 | 0.484665 | 0.000431965 | 5.39957e-06 | 0 | 2(Loss) | true |
