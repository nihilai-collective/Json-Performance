
----
### Github Events Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5781.8 | 0.0325895 | 1600.53ms | 53331 | 2560 | 21039.1 | 8796.64 | 0.0508043 | 0.888709 | 4.24768 | 0.715944 | 0.00169075 | 7.89585e-06 | 2.38048e-06 | 1(Win) | true |
| simdjson (ondemand) | 4094.53 | 0.027468 | 1963.94ms | 53331 | 2560 | 29802.1 | 12421.6 | 0.00111637 | 1.26091 | 5.89333 | 0.945304 | 0.0023089 | 5.43481e-06 | 1.47223e-06 | 2(Loss) | true |
