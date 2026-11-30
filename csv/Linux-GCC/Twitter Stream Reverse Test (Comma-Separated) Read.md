
----
### Twitter Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 752.099 | 0.145883 | 8566.49ms | 4219119 | 30 | 1.82735e+09 | 5.34992e+06 | 0.442379 | 6.73822 | 25.9613 | 4.75426 | 0.0224645 | 0.054022 | 0.00105753 | 1(Win) | true |
| simdjson (ondemand) | 304.712 | 0.166755 | 9485.58ms | 4219119 | 40 | 1.93946e+10 | 1.32048e+07 | 0.128612 | 16.3912 | 64.3254 | 13.2787 | 0.0864074 | 0.056404 | 0.00645972 | 2(Loss) | true |
