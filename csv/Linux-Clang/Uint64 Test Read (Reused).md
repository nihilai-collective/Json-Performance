
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 676.347 | 0.0682935 | 911.677ms | 1213 | 4890 | 6671.9 | 1710.37 | 0.108281 | 7.71031 | 35.8013 | 6.61171 | 0.00345979 | 0.000159148 | 4.13044e-05 | 1(Win) | true |
| simdjson (ondemand) | 371.636 | 0.0373176 | 1033.25ms | 1213 | 4890 | 6598.13 | 3112.74 | 0.499395 | 13.9354 | 57.8895 | 11.7164 | 0.017656 | 0.000228101 | 8.51377e-05 | 2(Loss) | true |
