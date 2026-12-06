
----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4174.88 | 0.124612 | 822.19ms | 4604 | 80 | 137.403 | 1051.7 | 0.116614 | 1.26001 | 6.25825 | 0.99066 | 0.000434405 | 1.35752e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3231.45 | 0.309346 | 870.298ms | 4604 | 640 | 11306.9 | 1358.74 | 0.141245 | 1.61914 | 7.04952 | 0.978715 | 0.000800595 | 1.15389e-05 | 3.73317e-06 | 2(Loss) | true |
