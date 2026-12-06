
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 456.686 | 0.0792895 | 5794.74ms | 1834197 | 80 | 7.37867e+08 | 3.83026e+06 | 0.766509 | 11.0984 | 53.888 | 11.4804 | 0.0426043 | 0.333966 | 0.000852519 | 1(Win) | true |
| simdjson (ondemand) | 285.144 | 0.122734 | 9224.08ms | 1834197 | 30 | 1.70066e+09 | 6.13454e+06 | 0.118209 | 17.791 | 97.2906 | 20.1326 | 0.0439704 | 0.789108 | 0.0016882 | 2(Loss) | true |
