
----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4073.92 | 0.0552879 | 2968.16ms | 83958 | 640 | 75568.4 | 19654 | 0.0266653 | 1.25714 | 6.13609 | 0.979895 | 0.00144155 | 4.68984e-06 | 1.47023e-06 | 1(Win) | true |
| simdjson (ondemand) | 3767.37 | 0.0492181 | 3159.19ms | 83958 | 320 | 35014.5 | 21253.2 | 0.0603215 | 1.36745 | 6.33872 | 0.927619 | 0.00233324 | 2.49381e-06 | 6.32757e-07 | 2(Loss) | true |
