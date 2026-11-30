
----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7721.22 | 0.0603116 | 4070.28ms | 264040 | 160 | 61899.9 | 32612.5 | 0.00348805 | 0.655253 | 3.32935 | 0.439835 | 0.00128577 | 3.953e-06 | 2.22504e-06 | 1(Win) | true |
| simdjson (ondemand) | 6381.14 | 0.0185364 | 4747.11ms | 264040 | 1280 | 68486.2 | 39461.3 | 0.000978025 | 0.792864 | 3.9015 | 0.41977 | 0.00132543 | 2.71917e-06 | 1.43207e-06 | 2(Loss) | true |
