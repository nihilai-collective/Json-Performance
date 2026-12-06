
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1156.36 | 0.0637439 | 1119.24ms | 4215 | 160 | 785.611 | 3476.21 | 0.0955617 | 4.50781 | 18.1794 | 3.70605 | 0.00160439 | 6.96916e-05 | 2.37248e-05 | 1(Win) | true |
| simdjson (ondemand) | 1145.65 | 0.048418 | 1119.28ms | 4215 | 4890 | 14112.8 | 3508.69 | 0.149609 | 4.50657 | 21.558 | 3.27676 | 0.00390591 | 7.83064e-05 | 1.07222e-05 | 2(Loss) | true |
