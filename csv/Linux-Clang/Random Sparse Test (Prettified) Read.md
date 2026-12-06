
----
### Random Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2867.92 | 0.0642111 | 6387.83ms | 728486 | 320 | 7.74245e+06 | 242245 | 0.0246603 | 1.76394 | 8.39182 | 1.47019 | 0.00240005 | 0.00319098 | 8.87972e-06 | 1(Win) | true |
| simdjson (ondemand) | 2587.27 | 0.122652 | 7065.02ms | 728486 | 320 | 3.47105e+07 | 268522 | 0.167932 | 1.93904 | 8.63108 | 1.35111 | 0.00457443 | 0.00690918 | 5.72677e-06 | 2(Loss) | true |
