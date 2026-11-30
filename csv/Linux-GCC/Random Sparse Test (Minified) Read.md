
----
### Random Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2648.65 | 0.0270708 | 7920.91ms | 409725 | 2560 | 4.08298e+06 | 147526 | 0.0300971 | 1.90972 | 8.98156 | 1.64005 | 0.00654221 | 0.000594865 | 2.64945e-05 | 1(Win) | true |
| simdjson (ondemand) | 2038.99 | 0.060753 | 5072.87ms | 409725 | 80 | 1.08438e+06 | 191636 | 0.0357445 | 2.47785 | 10.6917 | 1.81945 | 0.00634551 | 0.00265819 | 1.00982e-05 | 2(Loss) | true |
