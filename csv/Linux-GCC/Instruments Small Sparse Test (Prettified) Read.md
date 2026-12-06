
----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6937.17 | 0.090871 | 823.588ms | 7932 | 2560 | 2513.57 | 1090.44 | 0.0273969 | 0.76492 | 3.52005 | 0.461801 | 0.000522261 | 1.28041e-05 | 1.13267e-06 | 1(Win) | true |
| simdjson (ondemand) | 6511.53 | 0.0418141 | 834.95ms | 7932 | 320 | 75.5082 | 1161.72 | 0.0400647 | 0.821184 | 3.81934 | 0.431417 | 0.000604356 | 2.00927e-05 | 3.93974e-07 | 2(Loss) | true |
