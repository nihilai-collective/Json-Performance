
----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6384.82 | 0.082171 | 754.887ms | 2821 | 4890 | 586.212 | 421.361 | 0.0203859 | 0.885901 | 3.55229 | 0.489188 | 0.000427193 | 4.03779e-05 | 2.09501e-05 | 1(Win) | true |
| simdjson (ondemand) | 5761.02 | 0.13988 | 760.641ms | 2821 | 640 | 273.087 | 466.986 | 0.0605979 | 0.96992 | 3.92733 | 0.434243 | 0.000466922 | 7.75434e-06 | 3.87717e-06 | 2(Loss) | true |
