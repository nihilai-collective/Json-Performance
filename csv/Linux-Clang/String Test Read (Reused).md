
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 1212.26 | 0.0677045 | 1094.18ms | 4215 | 2560 | 12902.7 | 3315.91 | 0.122577 | 4.26495 | 19.6806 | 3.28841 | 0.00285365 | 7.0433e-05 | 2.76171e-05 | 1(Win) | true |
| Jsonifier (generic) | 936.59 | 0.0568593 | 1196.54ms | 4215 | 2560 | 15245.4 | 4291.88 | 0.0667148 | 5.56502 | 22.8074 | 4.10249 | 0.00260065 | 4.66155e-05 | 1.10283e-05 | 2(Loss) | true |
