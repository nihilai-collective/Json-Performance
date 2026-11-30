
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 772.45 | 0.0300239 | 1292.42ms | 4604 | 2560 | 7455.98 | 5684.15 | 0.16127 | 6.70435 | 27.1284 | 5.42528 | 0.00515856 | 0.000110637 | 4.27617e-05 | 1(Win) | true |
| simdjson (ondemand) | 558.149 | 0.0228068 | 1516.39ms | 4604 | 4890 | 15740.1 | 7866.56 | 0.150732 | 9.18304 | 36.5847 | 6.98936 | 0.0102955 | 7.80863e-05 | 3.15365e-05 | 2(Loss) | true |
