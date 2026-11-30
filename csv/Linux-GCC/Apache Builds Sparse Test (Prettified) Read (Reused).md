
----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4448.39 | 0.0440861 | 3906.68ms | 124597 | 2560 | 355020 | 26711.9 | 0.0663768 | 1.13748 | 5.77768 | 0.935851 | 0.00213908 | 7.75939e-06 | 4.76536e-06 | 1(Win) | true |
| simdjson (ondemand) | 2981.31 | 0.0388505 | 5192.23ms | 124597 | 2560 | 613808 | 39856.6 | 0.0888307 | 1.69568 | 6.76595 | 1.12937 | 0.005095 | 7.38945e-06 | 3.99726e-06 | 2(Loss) | true |
