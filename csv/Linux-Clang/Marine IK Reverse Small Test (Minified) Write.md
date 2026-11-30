
----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2465.05 | 0.136167 | 929.864ms | 4918 | 4890 | 32823.1 | 1902.66 | 0.186276 | 2.09358 | 7.83144 | 0.95425 | 0.000584015 | 0.000110774 | 4.82348e-05 | 1(Win) | true |
| Glaze | 808.907 | 0.0682918 | 1283.58ms | 4604 | 4890 | 67192.4 | 5427.96 | 0.0968242 | 6.27722 | 12.9891 | 1.08688 | 0.00156066 | 0.000156261 | 7.10239e-05 | 2(Loss) | true |
