
----
### Google Maps Response Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1229.46 | 0.0756534 | 5198.76ms | 4203058 | 80 | 4.86688e+08 | 3.26026e+06 | 0.0297128 | 4.11909 | 19.5931 | 3.68224 | 0.0179109 | 0.0878544 | 0.00419752 | 1(Win) | true |
| simdjson (ondemand) | 801.704 | 0.0897438 | 7848.33ms | 4203058 | 30 | 6.03995e+08 | 4.99979e+06 | 0.0534855 | 6.30695 | 23.9746 | 5.12934 | 0.0285416 | 0.105482 | 0.00437135 | 2(Loss) | true |
