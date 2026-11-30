
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2015.93 | 0.0401675 | 1038.42ms | 6701 | 2560 | 4150.67 | 3170.03 | 0.0332816 | 2.5704 | 10.2368 | 1.8924 | 0.000547318 | 2.85055e-05 | 5.18812e-06 | 1(Win) | true |
| simdjson (ondemand) | 1897.98 | 0.059132 | 1060.47ms | 6701 | 160 | 634.25 | 3367.04 | 0.0207855 | 2.74787 | 10.91 | 1.88837 | 0.00062957 | 8.301e-05 | 5.68945e-05 | 2(Loss) | true |
