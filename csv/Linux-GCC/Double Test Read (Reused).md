
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 804.373 | 0.0867268 | 936.688ms | 1811 | 160 | 554.816 | 2147.14 | 0.302183 | 6.44164 | 31.3114 | 6.37548 | 0.00111126 | 0.000103534 | 3.10602e-05 | 1(Win) | true |
| simdjson (ondemand) | 453.433 | 0.0974264 | 1101.39ms | 1811 | 2560 | 35253.6 | 3808.95 | 0.119156 | 11.3398 | 56.7841 | 11.2662 | 0.00059683 | 0.000139555 | 3.77468e-05 | 2(Loss) | true |
