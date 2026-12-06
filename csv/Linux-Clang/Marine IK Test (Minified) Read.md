
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 899.426 | 0.0890223 | 6067.44ms | 1834197 | 80 | 2.398e+08 | 1.94482e+06 | 0.128351 | 5.61112 | 22.8373 | 4.30646 | 0.0352266 | 0.118564 | 0.000758247 | 1(Win) | true |
| simdjson (ondemand) | 882.096 | 0.0947851 | 6178.09ms | 1834197 | 80 | 2.82638e+08 | 1.98303e+06 | 0.00611589 | 5.76193 | 24.9443 | 3.94534 | 0.0286508 | 0.124403 | 0.000887752 | 2(Loss) | true |
