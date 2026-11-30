
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 1236.03 | 0.046221 | 1092.34ms | 4215 | 4890 | 11049.1 | 3252.15 | 0.0148553 | 4.15856 | 19.6828 | 3.29277 | 0.00264655 | 3.76977e-05 | 8.44195e-06 | 1(Win) | true |
| Jsonifier (generic) | 835.643 | 0.0475319 | 1253.24ms | 4215 | 4890 | 25564.2 | 4810.35 | 0.20585 | 6.15647 | 21.9851 | 4.32029 | 0.00406194 | 5.45331e-05 | 1.70295e-05 | 2(Loss) | true |
