
----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6343.8 | 0.0877823 | 756.154ms | 2889 | 1280 | 186.046 | 434.309 | 0.010612 | 0.88591 | 3.54102 | 0.461059 | 0.000660371 | 2.46084e-05 | 1.89296e-06 | 1(Win) | true |
| simdjson (ondemand) | 5608.09 | 0.0585764 | 760.658ms | 2889 | 640 | 53.0019 | 491.284 | 0.0826231 | 1.00116 | 3.96677 | 0.436483 | 0.000693363 | 1.7307e-05 | 2.16338e-06 | 2(Loss) | true |
