
----
### Random Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 871.161 | 0.078926 | 8163.06ms | 4506446 | 40 | 6.06419e+08 | 4.93328e+06 | 0.174558 | 5.79802 | 26.2127 | 5.36758 | 0.0157975 | 0.0808998 | 0.0187608 | 1(Win) | true |
| simdjson (ondemand) | 492.901 | 0.0676608 | 6480.74ms | 4506446 | 40 | 1.39214e+09 | 8.71916e+06 | 0.334032 | 10.2417 | 47.0598 | 8.47264 | 0.0272883 | 0.0864901 | 0.0105417 | 2(Loss) | true |
