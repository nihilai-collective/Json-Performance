
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1575.16 | 0.0269234 | 6498.18ms | 94653 | 4890 | 1.16409e+06 | 57307.2 | 0.0293535 | 3.20437 | 14.2544 | 2.81096 | 0.00906328 | 3.68583e-05 | 2.3649e-05 | 1(Win) | true |
| simdjson (ondemand) | 1274.89 | 0.0231783 | 7844.05ms | 94653 | 4890 | 1.31704e+06 | 70804.7 | 0.125529 | 3.95537 | 15.8326 | 3.09904 | 0.011002 | 4.11275e-05 | 2.86268e-05 | 2(Loss) | true |
