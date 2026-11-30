
----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3155.44 | 0.133754 | 2740.2ms | 56369 | 640 | 332317 | 17036.5 | 0.203092 | 1.60199 | 7.9171 | 1.35839 | 0.00330016 | 6.9575e-06 | 2.467e-06 | 1(Win) | true |
| simdjson (ondemand) | 2604.34 | 0.208547 | 3087.83ms | 56369 | 2560 | 4.74388e+06 | 20641.5 | 0.220909 | 1.94779 | 8.5546 | 1.35237 | 0.00341147 | 1.55158e-05 | 6.60408e-06 | 2(Loss) | true |
