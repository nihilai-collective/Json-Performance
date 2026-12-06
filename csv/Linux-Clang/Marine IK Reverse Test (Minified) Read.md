
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 440.77 | 0.126992 | 5969.72ms | 1834197 | 30 | 7.61975e+08 | 3.96857e+06 | 0.0941156 | 11.4672 | 56.0859 | 12.1105 | 0.0413387 | 0.332964 | 0.000532767 | 1(Win) | true |
| simdjson (ondemand) | 280.516 | 0.125178 | 9329.66ms | 1834197 | 40 | 2.43723e+09 | 6.23575e+06 | 0.334078 | 18.0362 | 100.577 | 20.2765 | 0.043341 | 0.789354 | 0.00530363 | 2(Loss) | true |
