
----
### Marine IK Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 386.76 | 0.0211878 | 1864.46ms | 4604 | 4890 | 28292.3 | 11352.6 | 0.391414 | 13.195 | 59.9509 | 12.9487 | 0.0151828 | 7.89302e-05 | 2.98043e-05 | 1(Win) | true |
| simdjson (ondemand) | 236.338 | 0.0802698 | 2619.29ms | 4604 | 320 | 71163.5 | 18578.1 | 0.0489559 | 21.6835 | 105.901 | 22.1812 | 0.0241964 | 3.52954e-05 | 4.07255e-06 | 2(Loss) | true |
