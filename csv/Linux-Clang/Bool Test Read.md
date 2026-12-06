
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 654.148 | 0.143905 | 842.58ms | 905 | 80 | 288.392 | 1319.39 | 0.225041 | 8.11523 | 37.5249 | 6.70055 | 0.00926796 | 4.14365e-05 | 2.76243e-05 | 1(Win) | true |
| simdjson (ondemand) | 495.984 | 0.0577271 | 901.661ms | 905 | 2560 | 2583.23 | 1740.13 | 0.0843861 | 10.5211 | 50.5039 | 9.81437 | 0.0369984 | 0.000131647 | 1.25173e-05 | 2(Loss) | true |
