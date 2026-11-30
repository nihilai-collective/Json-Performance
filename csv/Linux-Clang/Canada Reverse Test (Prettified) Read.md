
----
### Canada Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1746.73 | 0.0910598 | 8852.16ms | 5212421 | 160 | 1.07449e+09 | 2.84586e+06 | 0.216785 | 2.88667 | 13.9169 | 2.66091 | 0.0104029 | 0.101663 | 0.00139014 | 1(Win) | true |
| simdjson (ondemand) | 1533.26 | 0.118518 | 10102.6ms | 5212421 | 160 | 2.3623e+09 | 3.24209e+06 | 0.11001 | 3.28963 | 15.1847 | 2.68296 | 0.0103742 | 0.121314 | 0.00313419 | 2(Loss) | true |
