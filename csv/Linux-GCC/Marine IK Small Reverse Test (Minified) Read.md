
----
### Marine IK Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 407.322 | 0.0881255 | 1812.24ms | 4604 | 320 | 28876.7 | 10779.5 | 0.457509 | 12.7422 | 58.2118 | 12.4722 | 0.0148437 | 4.95493e-05 | 1.15389e-05 | 1(Win) | true |
| simdjson (ondemand) | 244.005 | 0.0637318 | 2532.64ms | 4604 | 4890 | 643124 | 17994.4 | 0.173198 | 21.0193 | 103.028 | 21.5769 | 0.0202725 | 0.000139871 | 5.4767e-05 | 2(Loss) | true |
