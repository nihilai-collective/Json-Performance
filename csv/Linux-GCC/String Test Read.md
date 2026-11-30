
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2866.53 | 0.274847 | 852.191ms | 4215 | 160 | 2376.75 | 1402.3 | 0.0606515 | 1.84901 | 8.6 | 1.09158 | 0.00211002 | 4.00356e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 2761.24 | 0.0507681 | 858.129ms | 4215 | 320 | 174.791 | 1455.77 | 0.142524 | 1.92289 | 9.88422 | 0.932622 | 0.00156509 | 4.4484e-05 | 2.9656e-06 | 2(Loss) | true |
