
----
### Canada Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2060.17 | 0.0706967 | 1352.88ms | 11579 | 80 | 1148.75 | 5360.04 | 0.0856604 | 2.52042 | 12.5712 | 2.35487 | 0.0004221 | 2.05113e-05 | 3.23862e-06 | 1(Win) | true |
| simdjson (ondemand) | 1820.99 | 0.0270381 | 1421.44ms | 11579 | 4890 | 13145.8 | 6064.05 | 0.118997 | 2.83268 | 13.8298 | 2.32058 | 0.00095563 | 3.3468e-05 | 9.02487e-06 | 2(Loss) | true |
