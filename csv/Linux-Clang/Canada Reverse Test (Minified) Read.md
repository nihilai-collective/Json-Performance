
----
### Canada Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 835.853 | 0.0777074 | 7997.21ms | 2251027 | 160 | 6.37304e+08 | 2.56833e+06 | 0.187935 | 6.03971 | 32.4451 | 6.30506 | 0.0140862 | 0.149382 | 0.000271123 | 1(Win) | true |
| simdjson (ondemand) | 745.967 | 0.0983898 | 8964.91ms | 2251027 | 80 | 6.41375e+08 | 2.8778e+06 | 0.301408 | 6.77195 | 35.2951 | 6.31473 | 0.012042 | 0.173301 | 0.000226946 | 2(Loss) | true |
