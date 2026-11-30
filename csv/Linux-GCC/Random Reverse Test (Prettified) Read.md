
----
### Random Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1296.42 | 0.132374 | 6424.28ms | 676745 | 30 | 1.30282e+07 | 497829 | 0.0811311 | 3.89595 | 17.8507 | 3.5356 | 0.0106483 | 0.0262219 | 2.90114e-05 | 1(Win) | true |
| simdjson (ondemand) | 750.784 | 0.0968796 | 5476.27ms | 676745 | 80 | 5.54848e+07 | 859627 | 0.113106 | 6.73206 | 28.6635 | 5.66545 | 0.02166 | 0.0502744 | 6.29299e-05 | 2(Loss) | true |
