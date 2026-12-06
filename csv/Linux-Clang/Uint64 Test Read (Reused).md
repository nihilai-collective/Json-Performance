
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 764.716 | 0.0794204 | 862.151ms | 1213 | 1280 | 1847.54 | 1512.73 | 0.00439003 | 6.90692 | 35.9662 | 6.61171 | 0.00351079 | 0.000169389 | 3.60676e-05 | 1(Win) | true |
| simdjson (ondemand) | 373.688 | 0.0741118 | 1020.13ms | 1213 | 1280 | 6737.34 | 3095.65 | 0.153044 | 13.9253 | 57.8895 | 11.7164 | 0.0161944 | 0.000125593 | 1.80338e-05 | 2(Loss) | true |
