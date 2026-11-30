
----
### Random Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3400.1 | 0.0449346 | 5043.15ms | 676745 | 640 | 4.65594e+06 | 189816 | 0.0733855 | 1.48546 | 6.39972 | 1.1029 | 0.00586877 | 0.00190241 | 1.55593e-05 | 1(Win) | true |
| simdjson (ondemand) | 3049 | 0.0191986 | 5605.76ms | 676745 | 1280 | 2.1139e+06 | 211674 | 0.0322108 | 1.65713 | 7.06981 | 1.09145 | 0.00543792 | 0.00828354 | 1.64263e-05 | 2(Loss) | true |
