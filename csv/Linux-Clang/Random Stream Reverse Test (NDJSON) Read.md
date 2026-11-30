
----
### Random Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 867.649 | 0.0427015 | 8210.66ms | 4506447 | 80 | 3.57896e+08 | 4.95325e+06 | 0.021082 | 5.81203 | 26.3546 | 5.35509 | 0.0153622 | 0.0805445 | 0.00490793 | 1(Win) | true |
| simdjson (ondemand) | 534.523 | 0.0945287 | 5999.95ms | 4506447 | 40 | 2.3106e+09 | 8.04022e+06 | 0.150736 | 9.43988 | 43.676 | 7.76791 | 0.0271572 | 0.078961 | 0.0146252 | 2(Loss) | true |
