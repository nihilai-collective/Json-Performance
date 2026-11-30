
----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2249.94 | 0.036307 | 1222.48ms | 11812 | 4890 | 16158.2 | 5006.7 | 0.317274 | 2.27577 | 10.3996 | 1.86624 | 0.00345676 | 1.73301e-05 | 2.25067e-06 | 1(Win) | true |
| simdjson (ondemand) | 2112.58 | 0.0741275 | 1266.32ms | 11812 | 80 | 1249.88 | 5332.24 | 0.0396332 | 2.45771 | 11.465 | 1.83771 | 0.00346787 | 1.58737e-05 | 0 | 2(Loss) | true |
