
----
### Apache Builds Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2009.57 | 0.0701896 | 8077.96ms | 4212000 | 80 | 1.57473e+08 | 1.99887e+06 | 0.0286623 | 2.50974 | 10.8637 | 1.97752 | 0.0134487 | 0.0664013 | 0.00760611 | 1(Win) | true |
| simdjson (ondemand) | 1579.57 | 0.111828 | 9705.37ms | 4212000 | 80 | 6.46975e+08 | 2.54302e+06 | 0.318836 | 3.19835 | 12.5947 | 2.34055 | 0.0110016 | 0.0661618 | 0.0143873 | 2(Loss) | true |
