
----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3128.83 | 0.0247843 | 2737.44ms | 56369 | 4890 | 88670.2 | 17181.4 | 0.100197 | 1.64375 | 8.19621 | 1.3809 | 0.00315039 | 1.78781e-05 | 7.94865e-06 | 1(Win) | true |
| simdjson (ondemand) | 2626.32 | 0.0293097 | 3060.52ms | 56369 | 2560 | 92140.5 | 20468.8 | 0.0159058 | 1.95736 | 8.57677 | 1.36657 | 0.00348012 | 7.2832e-06 | 2.39771e-06 | 2(Loss) | true |
