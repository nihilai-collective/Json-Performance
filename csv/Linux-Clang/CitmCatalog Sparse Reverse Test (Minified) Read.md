
----
### CitmCatalog Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3029.07 | 0.0214124 | 8428.24ms | 500299 | 2560 | 2.91215e+06 | 157515 | 0.0568315 | 1.68992 | 9.58575 | 1.81849 | 0.00205197 | 2.33969e-05 | 1.78307e-05 | 1(Win) | true |
| simdjson (ondemand) | 2894.86 | 0.0585314 | 8790.22ms | 500299 | 80 | 744510 | 164817 | 0.00306391 | 1.74587 | 10.122 | 1.72813 | 0.00209914 | 9.8591e-05 | 1.12433e-06 | 2(Loss) | true |
