
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 745.046 | 0.0843642 | 867.513ms | 1213 | 320 | 549.063 | 1552.67 | 0.118283 | 7.09105 | 34.911 | 6.66859 | 0.00211511 | 0.00010305 | 7.72877e-06 | 1(Win) | true |
| simdjson (ondemand) | 368.903 | 0.0617036 | 1028.04ms | 1213 | 40 | 149.754 | 3135.8 | 0.0870895 | 14.1454 | 58.7181 | 11.8104 | 0.0041014 | 6.18302e-05 | 0 | 2(Loss) | true |
