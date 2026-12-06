
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1246.95 | 0.150644 | 1111.04ms | 5094 | 320 | 11022.5 | 3895.93 | 0.21267 | 4.16792 | 17.5342 | 3.19533 | 0.00366056 | 7.54564e-05 | 2.26983e-05 | 1(Win) | true |
| simdjson (ondemand) | 1073.85 | 0.121873 | 1194.08ms | 5094 | 640 | 19454.9 | 4523.93 | 0.299036 | 4.83332 | 18.2464 | 3.27385 | 0.00498871 | 0.00012208 | 8.03642e-05 | 2(Loss) | true |
