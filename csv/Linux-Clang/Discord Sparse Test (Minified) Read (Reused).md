
----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2933.81 | 0.241658 | 2862.3ms | 56369 | 40 | 78429.8 | 18323.5 | 0.042232 | 1.75811 | 8.417 | 1.42075 | 0.00289964 | 4.87857e-06 | 4.43506e-07 | 1(Win) | true |
| simdjson (ondemand) | 2681.91 | 0.0305943 | 3021.02ms | 56369 | 1280 | 48137.3 | 20044.5 | 0.11198 | 1.92129 | 8.82609 | 1.35346 | 0.0034424 | 1.72136e-05 | 1.10877e-05 | 2(Loss) | true |
