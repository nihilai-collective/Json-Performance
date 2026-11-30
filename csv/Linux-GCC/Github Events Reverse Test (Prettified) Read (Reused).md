
----
### Github Events Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1304.56 | 0.0210286 | 6080.07ms | 65103 | 4890 | 489781 | 47592.2 | 0.118309 | 3.92093 | 14.7269 | 2.84331 | 0.0110838 | 2.18782e-05 | 1.31992e-05 | 1(Win) | true |
| simdjson (ondemand) | 657.003 | 0.0371052 | 5527.48ms | 65103 | 2560 | 3.14759e+06 | 94500.4 | 0.234798 | 7.72047 | 28.3763 | 5.65093 | 0.0465522 | 7.39213e-05 | 5.13429e-05 | 2(Loss) | true |
